CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -Wpedantic

EXECUTAVEL := build/maximo_folhas
FONTES_GRAFO := src/grafo/grafo.cpp src/grafo/leitor_metis.cpp
CABECALHOS_GRAFO := src/grafo/grafo.hpp src/grafo/leitor_metis.hpp
TESTE_GRAFO := build/teste_grafo
FONTES_CONTAGEM := src/contagem/contagem.cpp
CABECALHOS_CONTAGEM := src/contagem/contagem.hpp
TESTE_CONTAGEM := build/teste_contagem
FONTES_VERIFICADOR := src/contagem/verificador.cpp $(FONTES_CONTAGEM)
CABECALHOS_VERIFICADOR := src/contagem/verificador.hpp $(CABECALHOS_CONTAGEM)
TESTE_VERIFICADOR := build/teste_verificador
FONTES_REGISTRO_CSV := src/contagem/registro_csv.cpp
CABECALHOS_REGISTRO_CSV := src/contagem/registro_csv.hpp
TESTE_REGISTRO_CSV := build/teste_registro_csv
TESTE_CLI := build/teste_cli
FONTES_ARVORE_PARCIAL := src/algoritmos/arvore_parcial.cpp
CABECALHOS_ARVORE_PARCIAL := src/algoritmos/arvore_parcial.hpp
TESTE_ARVORE_PARCIAL := build/teste_arvore_parcial
FONTES_GULOSO := src/algoritmos/guloso.cpp $(FONTES_ARVORE_PARCIAL)
CABECALHOS_GULOSO := src/algoritmos/guloso.hpp $(CABECALHOS_ARVORE_PARCIAL)
TESTE_GULOSO := build/teste_guloso
FONTES_GULOSO_RANDOMIZADO := src/algoritmos/guloso_randomizado.cpp $(FONTES_ARVORE_PARCIAL)
CABECALHOS_GULOSO_RANDOMIZADO := src/algoritmos/guloso_randomizado.hpp $(CABECALHOS_ARVORE_PARCIAL)
TESTE_GULOSO_RANDOMIZADO := build/teste_guloso_randomizado
FONTES_GULOSO_REATIVO := src/algoritmos/guloso_reativo.cpp $(FONTES_GULOSO_RANDOMIZADO)
CABECALHOS_GULOSO_REATIVO := src/algoritmos/guloso_reativo.hpp $(CABECALHOS_GULOSO_RANDOMIZADO)
TESTE_GULOSO_REATIVO := build/teste_guloso_reativo
FONTES := src/cli/main.cpp $(FONTES_GRAFO) $(FONTES_VERIFICADOR) $(FONTES_REGISTRO_CSV) src/algoritmos/guloso.cpp $(FONTES_GULOSO_REATIVO)
CABECALHOS := $(CABECALHOS_GRAFO) $(CABECALHOS_VERIFICADOR) $(CABECALHOS_REGISTRO_CSV) $(CABECALHOS_GULOSO) $(CABECALHOS_GULOSO_REATIVO)
SEMENTES_PILOTO ?= 1
CSV_PILOTO ?= build/piloto.csv
INSTANCIAS_PILOTO := $(sort $(wildcard experimentos/instancias/metis/*.graph))
EXECUCOES_EXPERIMENTO ?= 10
CSV_EXPERIMENTO ?= experimentos/resultados/execucoes_finais.csv
CSV_CONSOLIDADO ?= experimentos/resultados/consolidado_final.csv

.PHONY: all test clean piloto resumir-piloto experimento consolidar-experimento

all: $(EXECUTAVEL)

$(EXECUTAVEL): $(FONTES) $(CABECALHOS) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) $(FONTES) $(LDLIBS) -o $@

test: $(TESTE_GRAFO) $(TESTE_CONTAGEM) $(TESTE_ARVORE_PARCIAL) $(TESTE_GULOSO) $(TESTE_GULOSO_RANDOMIZADO) $(TESTE_GULOSO_REATIVO) $(TESTE_VERIFICADOR) $(TESTE_REGISTRO_CSV) $(TESTE_CLI) $(EXECUTAVEL)
	./$(TESTE_GRAFO)
	./$(TESTE_CONTAGEM)
	./$(TESTE_ARVORE_PARCIAL)
	./$(TESTE_GULOSO)
	./$(TESTE_GULOSO_RANDOMIZADO)
	./$(TESTE_GULOSO_REATIVO)
	./$(TESTE_VERIFICADOR)
	./$(TESTE_REGISTRO_CSV)
	./$(TESTE_CLI) ./$(EXECUTAVEL)

piloto: all
	@test -n "$(INSTANCIAS_PILOTO)" || { printf 'Nenhuma instancia METIS encontrada em experimentos/instancias/metis\n' >&2; exit 1; }
	@case "$(SEMENTES_PILOTO)" in ''|*[!0-9]*) printf 'SEMENTES_PILOTO deve ser um inteiro positivo\n' >&2; exit 1;; esac
	@test "$(SEMENTES_PILOTO)" -gt 0 || { printf 'SEMENTES_PILOTO deve ser um inteiro positivo\n' >&2; exit 1; }
	@set -eu; \
	for instancia in $(INSTANCIAS_PILOTO); do \
		./$(EXECUTAVEL) --csv "$(CSV_PILOTO)" --guloso "$$instancia" >/dev/null; \
		semente=1; \
		while [ "$$semente" -le "$(SEMENTES_PILOTO)" ]; do \
			for alfa in 0.05 0.15 0.30; do \
				./$(EXECUTAVEL) --csv "$(CSV_PILOTO)" --randomizado "$$alfa" 30 "$$semente" "$$instancia" >/dev/null; \
			done; \
			./$(EXECUTAVEL) --csv "$(CSV_PILOTO)" --reativo 0.05,0.10,0.15,0.30,0.50 300 30 "$$semente" "$$instancia" >/dev/null; \
			semente=$$((semente + 1)); \
		done; \
	done

resumir-piloto:
	@test -f "$(CSV_PILOTO)" || { printf 'Arquivo CSV nao encontrado: %s\n' "$(CSV_PILOTO)" >&2; exit 1; }
	@printf 'instancia,algoritmo,alfa,execucoes,melhor_folhas,media_folhas,tempo_medio_segundos\n'
	@LC_ALL=C awk -F',' 'NR == 1 { next } { chave = $$2 "," $$5 "," $$6; execucoes[chave]++; somaFolhas[chave] += $$11; somaTempo[chave] += $$10; if (!(chave in melhor) || $$11 + 0 > melhor[chave] + 0) { melhor[chave] = $$11 } } END { for (chave in execucoes) { printf "%s,%d,%d,%.4f,%.6f\n", chave, execucoes[chave], melhor[chave], somaFolhas[chave] / execucoes[chave], somaTempo[chave] / execucoes[chave] } }' "$(CSV_PILOTO)" | sort

experimento: all
	@test -n "$(INSTANCIAS_PILOTO)" || { printf 'Nenhuma instancia METIS encontrada em experimentos/instancias/metis\n' >&2; exit 1; }
	@case "$(EXECUCOES_EXPERIMENTO)" in ''|*[!0-9]*) printf 'EXECUCOES_EXPERIMENTO deve ser um inteiro positivo\n' >&2; exit 1;; esac
	@test "$(EXECUCOES_EXPERIMENTO)" -gt 0 || { printf 'EXECUCOES_EXPERIMENTO deve ser um inteiro positivo\n' >&2; exit 1; }
	@test ! -e "$(CSV_EXPERIMENTO)" || { printf 'Arquivo CSV ja existe: %s (remova ou informe outro CSV_EXPERIMENTO)\n' "$(CSV_EXPERIMENTO)" >&2; exit 1; }
	@mkdir -p "$(dir $(CSV_EXPERIMENTO))"
	@set -eu; \
	for instancia in $(INSTANCIAS_PILOTO); do \
		execucao=1; \
		while [ "$$execucao" -le "$(EXECUCOES_EXPERIMENTO)" ]; do \
			./$(EXECUTAVEL) --csv "$(CSV_EXPERIMENTO)" --guloso "$$instancia" >/dev/null; \
			for alfa in 0.05 0.15 0.30; do \
				./$(EXECUTAVEL) --csv "$(CSV_EXPERIMENTO)" --randomizado "$$alfa" 30 "$$execucao" "$$instancia" >/dev/null; \
			done; \
			./$(EXECUTAVEL) --csv "$(CSV_EXPERIMENTO)" --reativo 0.05,0.10,0.15,0.30,0.50 300 30 "$$execucao" "$$instancia" >/dev/null; \
			execucao=$$((execucao + 1)); \
		done; \
	done

consolidar-experimento:
	@test -f "$(CSV_EXPERIMENTO)" || { printf 'Arquivo CSV nao encontrado: %s\n' "$(CSV_EXPERIMENTO)" >&2; exit 1; }
	@mkdir -p "$(dir $(CSV_CONSOLIDADO))"
	@{ \
		printf 'instancia,vertices,arestas,algoritmo,alfa,execucoes,melhor_folhas,media_folhas,tempo_medio_segundos\n'; \
		LC_ALL=C awk -F',' 'NR == 1 { next } { chave = $$2 "," $$3 "," $$4 "," $$5 "," $$6; execucoes[chave]++; somaFolhas[chave] += $$11; somaTempo[chave] += $$10; if (!(chave in melhor) || $$11 + 0 > melhor[chave] + 0) { melhor[chave] = $$11 } } END { for (chave in execucoes) { printf "%s,%d,%d,%.4f,%.6f\n", chave, execucoes[chave], melhor[chave], somaFolhas[chave] / execucoes[chave], somaTempo[chave] / execucoes[chave] } }' "$(CSV_EXPERIMENTO)" | sort; \
	} > "$(CSV_CONSOLIDADO)"
	@printf 'Consolidado salvo em %s\n' "$(CSV_CONSOLIDADO)"

$(TESTE_GRAFO): tests/teste_grafo.cpp $(FONTES_GRAFO) $(CABECALHOS_GRAFO) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_grafo.cpp $(FONTES_GRAFO) $(LDLIBS) -o $@

$(TESTE_CONTAGEM): tests/teste_contagem.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) $(CABECALHOS_GRAFO) $(CABECALHOS_CONTAGEM) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_contagem.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) $(LDLIBS) -o $@

$(TESTE_ARVORE_PARCIAL): tests/teste_arvore_parcial.cpp $(FONTES_GRAFO) $(FONTES_ARVORE_PARCIAL) $(CABECALHOS_GRAFO) $(CABECALHOS_ARVORE_PARCIAL) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_arvore_parcial.cpp $(FONTES_GRAFO) $(FONTES_ARVORE_PARCIAL) $(LDLIBS) -o $@

$(TESTE_GULOSO): tests/teste_guloso.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) $(FONTES_GULOSO) $(CABECALHOS_GRAFO) $(CABECALHOS_CONTAGEM) $(CABECALHOS_GULOSO) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_guloso.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) $(FONTES_GULOSO) $(LDLIBS) -o $@

$(TESTE_GULOSO_RANDOMIZADO): tests/teste_guloso_randomizado.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) $(FONTES_GULOSO) $(FONTES_GULOSO_RANDOMIZADO) $(CABECALHOS_GRAFO) $(CABECALHOS_CONTAGEM) $(CABECALHOS_GULOSO) $(CABECALHOS_GULOSO_RANDOMIZADO) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_guloso_randomizado.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) src/algoritmos/guloso.cpp $(FONTES_GULOSO_RANDOMIZADO) $(LDLIBS) -o $@

$(TESTE_GULOSO_REATIVO): tests/teste_guloso_reativo.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) $(FONTES_GULOSO) $(FONTES_GULOSO_REATIVO) $(CABECALHOS_GRAFO) $(CABECALHOS_CONTAGEM) $(CABECALHOS_GULOSO) $(CABECALHOS_GULOSO_REATIVO) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_guloso_reativo.cpp $(FONTES_GRAFO) $(FONTES_CONTAGEM) src/algoritmos/guloso.cpp $(FONTES_GULOSO_REATIVO) $(LDLIBS) -o $@

$(TESTE_VERIFICADOR): tests/teste_verificador.cpp $(FONTES_GRAFO) $(FONTES_VERIFICADOR) $(FONTES_GULOSO) $(FONTES_GULOSO_REATIVO) $(CABECALHOS_GRAFO) $(CABECALHOS_VERIFICADOR) $(CABECALHOS_GULOSO) $(CABECALHOS_GULOSO_REATIVO) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_verificador.cpp $(FONTES_GRAFO) $(FONTES_VERIFICADOR) src/algoritmos/guloso.cpp $(FONTES_GULOSO_REATIVO) $(LDLIBS) -o $@

$(TESTE_REGISTRO_CSV): tests/teste_registro_csv.cpp $(FONTES_REGISTRO_CSV) $(CABECALHOS_REGISTRO_CSV) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_registro_csv.cpp $(FONTES_REGISTRO_CSV) $(LDLIBS) -o $@

$(TESTE_CLI): tests/teste_cli.cpp Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_cli.cpp $(LDLIBS) -o $@

clean:
	rm -f -- $(EXECUTAVEL) $(TESTE_GRAFO) $(TESTE_CONTAGEM) $(TESTE_ARVORE_PARCIAL) $(TESTE_GULOSO) $(TESTE_GULOSO_RANDOMIZADO) $(TESTE_GULOSO_REATIVO) $(TESTE_VERIFICADOR) $(TESTE_REGISTRO_CSV) $(TESTE_CLI)
