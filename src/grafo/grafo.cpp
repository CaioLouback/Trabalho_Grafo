#include "grafo.hpp"

#include <algorithm>
#include <stdexcept>

using namespace std;

namespace {
string gerarRotulo(size_t indice) {
    constexpr char alfabeto[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string rotulo;
    while (true) {
        rotulo += alfabeto[indice % 26];
        if (indice < 26) {
            break;
        }
        indice = indice / 26 - 1;
    }
    reverse(rotulo.begin(), rotulo.end());
    return rotulo;
}
}

Grafo::Grafo(size_t quantidadeDeVertices) : adjacencias(quantidadeDeVertices) {
    vertices.reserve(quantidadeDeVertices);
    for (size_t indice = 0; indice < quantidadeDeVertices; ++indice) {
        vertices.push_back({indice, gerarRotulo(indice)});
    }
}

void Grafo::adicionarAresta(Aresta aresta) {
    if (aresta.primeiroVertice >= vertices.size() || aresta.segundoVertice >= vertices.size()) {
        throw out_of_range("Aresta com vertice inexistente");
    }
    if (aresta.primeiroVertice == aresta.segundoVertice) {
        throw invalid_argument("Lacos nao sao permitidos");
    }

    auto& vizinhosDoPrimeiro = adjacencias[aresta.primeiroVertice];
    auto& vizinhosDoSegundo = adjacencias[aresta.segundoVertice];
    const bool arestaJaExiste = find(vizinhosDoPrimeiro.begin(), vizinhosDoPrimeiro.end(), aresta.segundoVertice)
        != vizinhosDoPrimeiro.end();
    if (arestaJaExiste) {
        throw invalid_argument("Aresta repetida");
    }

    vizinhosDoPrimeiro.push_back(aresta.segundoVertice);
    try {
        vizinhosDoSegundo.push_back(aresta.primeiroVertice);
    } catch (...) {
        vizinhosDoPrimeiro.pop_back();
        throw;
    }
    ++totalDeArestas;
}

size_t Grafo::quantidadeDeVertices() const {
    return vertices.size();
}

size_t Grafo::quantidadeDeArestas() const {
    return totalDeArestas;
}

const Vertice& Grafo::vertice(size_t indice) const {
    return vertices.at(indice);
}

const vector<size_t>& Grafo::vizinhosDoVertice(size_t indice) const {
    return adjacencias.at(indice);
}

size_t Grafo::grauDoVertice(size_t indice) const {
    return vizinhosDoVertice(indice).size();
}
