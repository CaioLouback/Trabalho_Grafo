#include "contagem/contagem.hpp"

#include <sstream>
#include <stdexcept>

using namespace std;

size_t contarFolhas(size_t quantidadeDeVertices, const vector<Aresta>& arestas) {
    vector<size_t> graus(quantidadeDeVertices, 0);
    for (const Aresta& aresta : arestas) {
        if (aresta.primeiroVertice >= quantidadeDeVertices || aresta.segundoVertice >= quantidadeDeVertices) {
            throw out_of_range("Vertice fora do intervalo na solucao");
        }
        ++graus[aresta.primeiroVertice];
        ++graus[aresta.segundoVertice];
    }

    size_t folhas = 0;
    for (size_t grau : graus) {
        if (grau == 1) {
            ++folhas;
        }
    }
    return folhas;
}

string formatarSolucao(const Grafo& grafo, const vector<Aresta>& arestas) {
    ostringstream saida;
    saida << "Folhas: " << contarFolhas(grafo.quantidadeDeVertices(), arestas) << '\n';

    saida << "Arestas:\n";
    for (const Aresta& aresta : arestas) {
        saida << grafo.vertice(aresta.primeiroVertice).rotulo << ' '
              << grafo.vertice(aresta.segundoVertice).rotulo << '\n';
    }

    saida << "Vertices:\n";
    for (size_t indice = 0; indice < grafo.quantidadeDeVertices(); ++indice) {
        saida << grafo.vertice(indice).rotulo << ' ' << indice + 1 << '\n';
    }
    return saida.str();
}
