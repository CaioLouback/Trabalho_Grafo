#include "algoritmos/guloso.hpp"
#include "contagem/contagem.hpp"
#include "grafo/leitor_metis.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

using namespace std;

void conferir(bool condicao, const char* mensagem) {
    if (!condicao) {
        cerr << mensagem << '\n';
        exit(EXIT_FAILURE);
    }
}

void conferirSolucao(const Grafo& grafo, const vector<Aresta>& esperadas, size_t folhas) {
    const auto arestas = construirArvoreGulosa(grafo);
    conferir(arestas.size() == esperadas.size(), "Quantidade de arestas incorreta");
    for (size_t indice = 0; indice < arestas.size(); ++indice) {
        conferir(arestas[indice].primeiroVertice == esperadas[indice].primeiroVertice &&
            arestas[indice].segundoVertice == esperadas[indice].segundoVertice, "Ordem de construcao incorreta");
    }
    conferir(contarFolhas(grafo.quantidadeDeVertices(), arestas) == folhas, "Quantidade de folhas incorreta");
}

void conferirGrafoInvalido(const Grafo& grafo) {
    try {
        construirArvoreGulosa(grafo);
    } catch (const invalid_argument&) {
        return;
    }
    conferir(false, "Grafo invalido aceito");
}

int main() {
    conferirSolucao(lerGrafoMetis("tests/instancias/desempate.graph"),
        {{0, 1}, {0, 2}, {0, 3}, {1, 4}, {3, 5}}, 3);
    conferirSolucao(lerGrafoMetis("tests/instancias/caminho4.graph"), {{1, 0}, {1, 2}, {2, 3}}, 2);
    conferirSolucao(lerGrafoMetis("tests/instancias/estrela5.graph"), {{0, 1}, {0, 2}, {0, 3}, {0, 4}}, 4);
    conferirSolucao(lerGrafoMetis("tests/instancias/vertice_unico.graph"), {}, 0);

    Grafo empateInicial(28);
    empateInicial.adicionarAresta({25, 26});
    for (size_t vertice = 0; vertice < 25; ++vertice) {
        empateInicial.adicionarAresta({vertice < 13 ? 25u : 26u, vertice});
    }
    empateInicial.adicionarAresta({26, 27});
    const auto arestasDoEmpateInicial = construirArvoreGulosa(empateInicial);
    conferir(!arestasDoEmpateInicial.empty() && arestasDoEmpateInicial.front().primeiroVertice == 26,
        "AA deveria ser a raiz no empate com Z");

    Grafo empateNaExpansao(27);
    empateNaExpansao.adicionarAresta({0, 25});
    empateNaExpansao.adicionarAresta({0, 26});
    empateNaExpansao.adicionarAresta({25, 1});
    empateNaExpansao.adicionarAresta({26, 1});
    for (size_t vertice = 2; vertice < 25; ++vertice) {
        empateNaExpansao.adicionarAresta({0, vertice});
    }
    const auto arestasDoEmpateNaExpansao = construirArvoreGulosa(empateNaExpansao);
    conferir(arestasDoEmpateNaExpansao.size() == 26 &&
        arestasDoEmpateNaExpansao.back().primeiroVertice == 26 &&
        arestasDoEmpateNaExpansao.back().segundoVertice == 1, "AA deveria expandir antes de Z");

    Grafo prioridadePorVizinhos(8);
    const vector<Aresta> arestasDoGrafo{{0, 1}, {0, 2}, {0, 3}, {0, 4}, {1, 5}, {2, 6}, {2, 7}};
    for (Aresta aresta : arestasDoGrafo) {
        prioridadePorVizinhos.adicionarAresta(aresta);
    }
    conferirSolucao(prioridadePorVizinhos, {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {2, 6}, {2, 7}, {1, 5}}, 5);

    conferirGrafoInvalido(Grafo(0));
    conferirGrafoInvalido(Grafo(2));
    cout << "teste_guloso: ok\n";
}
