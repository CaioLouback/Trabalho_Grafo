#include "algoritmos/guloso.hpp"
#include "algoritmos/guloso_randomizado.hpp"
#include "algoritmos/guloso_reativo.hpp"
#include "contagem/contagem.hpp"
#include "contagem/verificador.hpp"
#include "grafo/leitor_metis.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

void conferir(bool condicao, const char* mensagem) {
    if (!condicao) {
        cerr << mensagem << '\n';
        exit(EXIT_FAILURE);
    }
}

template <typename Excecao, typename Operacao>
void conferirExcecao(Operacao operacao, const char* mensagem) {
    try {
        operacao();
    } catch (const Excecao&) {
        return;
    }
    conferir(false, mensagem);
}

struct CasoManual {
    string caminho;
    vector<Aresta> arestas;
    size_t folhas;
};

Grafo criarGrafoArmadilhaGulosa() {
    Grafo grafo(8);
    const vector<Aresta> arestas{
        {0, 1}, {0, 2}, {0, 4}, {0, 5}, {0, 7},
        {6, 1}, {6, 2}, {6, 3}, {6, 7},
        {7, 4}, {7, 5}
    };
    for (Aresta aresta : arestas) {
        grafo.adicionarAresta(aresta);
    }
    return grafo;
}

int main() {
    const vector<CasoManual> casosManuais{
        {"tests/instancias/desempate.graph", {{0, 1}, {0, 2}, {0, 3}, {1, 4}, {3, 5}}, 3},
        {"tests/instancias/desempate.graph", {{1, 0}, {2, 0}, {0, 3}, {4, 1}, {5, 3}}, 3},
        {"tests/instancias/caminho4.graph", {{0, 1}, {1, 2}, {2, 3}}, 2},
        {"tests/instancias/ciclo4.graph", {{0, 1}, {1, 2}, {2, 3}}, 2},
        {"tests/instancias/estrela5.graph", {{0, 1}, {0, 2}, {0, 3}, {0, 4}}, 4},
        {"tests/instancias/k4.graph", {{0, 1}, {0, 2}, {0, 3}}, 3},
        {"tests/instancias/vertice_unico.graph", {}, 0}
    };

    for (const CasoManual& caso : casosManuais) {
        const Grafo grafo = lerGrafoMetis(caso.caminho);
        validarArvoreGeradora(grafo, caso.arestas);
        conferir(verificarSolucao(grafo, caso.arestas) == caso.folhas,
            "Contagem recalculada incorreta no caso manual");
        conferir(verificarSolucao(grafo, caso.arestas, caso.folhas) == caso.folhas,
            "Verificacao com folhas reportadas falhou no caso manual");
        conferir(solucaoValida(grafo, caso.arestas, caso.folhas),
            "solucaoValida retornou falso para caso manual valido");
    }

    vector<Grafo> grafosParaTestar{
        lerGrafoMetis("tests/instancias/desempate.graph"),
        lerGrafoMetis("tests/instancias/caminho4.graph"),
        lerGrafoMetis("tests/instancias/ciclo4.graph"),
        lerGrafoMetis("tests/instancias/estrela5.graph"),
        lerGrafoMetis("tests/instancias/k4.graph"),
        lerGrafoMetis("tests/instancias/vertice_unico.graph"),
        criarGrafoArmadilhaGulosa()
    };

    for (const Grafo& grafo : grafosParaTestar) {
        const auto solucaoGulosa = construirArvoreGulosa(grafo);
        const size_t folhasGulosas = contarFolhas(grafo.quantidadeDeVertices(), solucaoGulosa);
        conferir(verificarSolucao(grafo, solucaoGulosa, folhasGulosas) == folhasGulosas,
            "Solucao do guloso deterministico reprovada pelo verificador");

        const auto solucaoRandomizada = construirArvoreGulosaRandomizada(grafo, 0.5, 30, 42);
        const size_t folhasRandomizadas = contarFolhas(grafo.quantidadeDeVertices(), solucaoRandomizada);
        conferir(verificarSolucao(grafo, solucaoRandomizada, folhasRandomizadas) == folhasRandomizadas,
            "Solucao do guloso randomizado reprovada pelo verificador");

        const auto solucaoReativa = construirArvoreGulosaReativa(grafo, {0.1, 0.3, 0.5}, 300, 30, 42);
        const size_t folhasReativas = contarFolhas(grafo.quantidadeDeVertices(), solucaoReativa);
        conferir(verificarSolucao(grafo, solucaoReativa, folhasReativas) == folhasReativas,
            "Solucao do guloso reativo reprovada pelo verificador");
    }

    const Grafo desempate = lerGrafoMetis("tests/instancias/desempate.graph");
    const Grafo ciclo4 = lerGrafoMetis("tests/instancias/ciclo4.graph");

    conferirExcecao<invalid_argument>([] { validarArvoreGeradora(Grafo(0), {}); },
        "Grafo vazio aceito pelo verificador");
    conferir(!solucaoValida(Grafo(0), {}, 0), "solucaoValida aceitou grafo vazio");

    conferirExcecao<out_of_range>([&] {
        validarArvoreGeradora(desempate, {{6, 1}, {0, 2}, {0, 3}, {1, 4}, {3, 5}});
    }, "Primeiro vertice fora do intervalo aceito");

    conferirExcecao<out_of_range>([&] {
        validarArvoreGeradora(desempate, {{0, 6}, {0, 2}, {0, 3}, {1, 4}, {3, 5}});
    }, "Segundo vertice fora do intervalo aceito");

    conferirExcecao<invalid_argument>([&] {
        validarArvoreGeradora(desempate, {{0, 0}, {0, 2}, {0, 3}, {1, 4}, {3, 5}});
    }, "Laco aceito pelo verificador");

    conferirExcecao<invalid_argument>([&] {
        validarArvoreGeradora(desempate, {{0, 1}, {0, 1}, {0, 3}, {1, 4}, {3, 5}});
    }, "Aresta duplicada aceita pelo verificador");

    conferirExcecao<invalid_argument>([&] {
        validarArvoreGeradora(desempate, {{0, 1}, {1, 0}, {0, 3}, {1, 4}, {3, 5}});
    }, "Aresta duplicada invertida aceita pelo verificador");

    conferirExcecao<invalid_argument>([&] {
        validarArvoreGeradora(desempate, {{0, 1}, {1, 2}, {0, 3}, {1, 4}, {3, 5}});
    }, "Aresta ausente do grafo aceita pelo verificador");

    conferirExcecao<invalid_argument>([&] {
        validarArvoreGeradora(desempate, {{0, 1}, {0, 2}, {0, 3}, {1, 4}});
    }, "Arvore com menos de n - 1 arestas aceita");

    conferirExcecao<invalid_argument>([&] {
        validarArvoreGeradora(ciclo4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}});
    }, "Subgrafo com mais de n - 1 arestas aceito");

    const vector<Aresta> cicloMaisComponenteIsolada{{0, 1}, {1, 4}, {4, 2}, {2, 0}, {3, 5}};
    conferirExcecao<invalid_argument>([&] {
        validarArvoreGeradora(desempate, cicloMaisComponenteIsolada);
    }, "Subgrafo desconexo com ciclo e n - 1 arestas aceito");
    conferir(!solucaoValida(desempate, cicloMaisComponenteIsolada, 2),
        "solucaoValida aceitou subgrafo desconexo com ciclo");

    const vector<Aresta> arvoreValidaDesempate{{0, 1}, {0, 2}, {0, 3}, {1, 4}, {3, 5}};
    conferirExcecao<invalid_argument>([&] {
        verificarSolucao(desempate, arvoreValidaDesempate, 4);
    }, "Objetivo reportado maior que o real foi aceito");
    conferirExcecao<invalid_argument>([&] {
        verificarSolucao(desempate, arvoreValidaDesempate, 2);
    }, "Objetivo reportado menor que o real foi aceito");
    conferir(!solucaoValida(desempate, arvoreValidaDesempate, 4),
        "solucaoValida aceitou objetivo incorreto");

    cout << "teste_verificador: ok\n";
}
