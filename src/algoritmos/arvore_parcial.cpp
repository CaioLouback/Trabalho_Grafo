#include "arvore_parcial.hpp"

#include <stdexcept>

using namespace std;

ArvoreParcial::ArvoreParcial(const Grafo& grafo, size_t verticeInicial)
    : grafo(grafo),
      incluidos(grafo.quantidadeDeVertices(), false),
      vizinhosExternos(grafo.quantidadeDeVertices()) {
    if (verticeInicial >= incluidos.size()) {
        throw out_of_range("Vertice inicial fora do intervalo");
    }
    for (size_t vertice = 0; vertice < incluidos.size(); ++vertice) {
        vizinhosExternos[vertice] = grafo.grauDoVertice(vertice);
    }
    incluir(verticeInicial);
}

void ArvoreParcial::expandir(size_t vertice) {
    if (!contem(vertice) || quantidadeDeVizinhosExternos(vertice) == 0) {
        throw invalid_argument("Vertice indisponivel para expansao");
    }

    arestasDaArvore.reserve(incluidos.size() - 1);
    for (size_t vizinho : grafo.vizinhosDoVertice(vertice)) {
        if (!incluidos[vizinho]) {
            arestasDaArvore.push_back({vertice, vizinho});
            incluir(vizinho);
        }
    }
}

bool ArvoreParcial::contem(size_t vertice) const {
    return incluidos.at(vertice);
}

size_t ArvoreParcial::quantidadeDeVizinhosExternos(size_t vertice) const {
    return vizinhosExternos.at(vertice);
}

vector<size_t> ArvoreParcial::candidatos() const {
    vector<size_t> candidatosDaArvore;
    for (size_t vertice = 0; vertice < incluidos.size(); ++vertice) {
        if (incluidos[vertice] && vizinhosExternos[vertice] > 0) {
            candidatosDaArvore.push_back(vertice);
        }
    }
    return candidatosDaArvore;
}

const vector<Aresta>& ArvoreParcial::arestas() const {
    return arestasDaArvore;
}

bool ArvoreParcial::completa() const {
    return quantidadeDeIncluidos == incluidos.size();
}

void ArvoreParcial::incluir(size_t vertice) {
    incluidos[vertice] = true;
    ++quantidadeDeIncluidos;
    for (size_t vizinho : grafo.vizinhosDoVertice(vertice)) {
        --vizinhosExternos[vizinho];
    }
}
