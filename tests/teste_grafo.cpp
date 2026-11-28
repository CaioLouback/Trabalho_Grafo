#include "grafo/grafo.hpp"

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

template <typename Erro>
void conferirRejeicao(Grafo& grafo, Aresta aresta) {
    try {
        grafo.adicionarAresta(aresta);
    } catch (const Erro&) {
        return;
    }
    conferir(false, "O grafo aceitou uma aresta invalida");
}

int main() {
    Grafo grafo(6);
    conferir(grafo.grauDoVertice(0) == 0, "Grafo inicial com vizinhos inesperados");
    const vector<Aresta> arestasDoExemplo{
        {0, 1}, {0, 2}, {0, 3}, {1, 4}, {2, 4}, {3, 5}, {4, 5}
    };
    for (Aresta aresta : arestasDoExemplo) {
        grafo.adicionarAresta(aresta);
    }

    conferirRejeicao<invalid_argument>(grafo, {1, 0});
    conferirRejeicao<invalid_argument>(grafo, {0, 0});
    conferirRejeicao<out_of_range>(grafo, {0, 6});

    const vector<vector<size_t>> adjacenciasEsperadas{
        {1, 2, 3}, {0, 4}, {0, 4}, {0, 5}, {1, 2, 5}, {3, 4}
    };
    conferir(grafo.quantidadeDeVertices() == 6, "Total de vertices incorreto");
    conferir(grafo.quantidadeDeArestas() == 7, "Total de arestas incorreto");
    for (size_t indice = 0; indice < adjacenciasEsperadas.size(); ++indice) {
        conferir(grafo.vizinhosDoVertice(indice) == adjacenciasEsperadas[indice], "Adjacencias incorretas");
        conferir(grafo.grauDoVertice(indice) == adjacenciasEsperadas[indice].size(), "Grau incorreto");
    }

    const Grafo grafoMaior(703);
    conferir(grafoMaior.vertice(0).rotulo == "A", "Rotulo inicial incorreto");
    conferir(grafoMaior.vertice(25).rotulo == "Z", "Rotulo de indice 25 incorreto");
    conferir(grafoMaior.vertice(26).rotulo == "AA", "Rotulo de indice 26 incorreto");
    conferir(grafoMaior.vertice(702).rotulo == "AAA", "Rotulo de indice 702 incorreto");
}
