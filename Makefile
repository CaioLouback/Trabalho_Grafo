CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -Wpedantic

EXECUTAVEL := build/maximo_folhas
FONTE_GRAFO := src/grafo/grafo.cpp
CABECALHO_GRAFO := src/grafo/grafo.hpp
FONTES := src/cli/main.cpp $(FONTE_GRAFO)
TESTE_GRAFO := build/teste_grafo

.PHONY: all test clean

all: $(EXECUTAVEL)

$(EXECUTAVEL): $(FONTES) $(CABECALHO_GRAFO) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $(LDFLAGS) $(FONTES) $(LDLIBS) -o $@

test: $(TESTE_GRAFO)
	./$(TESTE_GRAFO)

$(TESTE_GRAFO): tests/teste_grafo.cpp $(FONTE_GRAFO) $(CABECALHO_GRAFO) Makefile
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 -Isrc $(LDFLAGS) tests/teste_grafo.cpp $(FONTE_GRAFO) $(LDLIBS) -o $@

clean:
	rm -f -- $(EXECUTAVEL) $(TESTE_GRAFO)
