#include "contagem/contagem.hpp"

#include <algorithm>
#include <set>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

size_t contarFolhas(size_t quantidadeDeVertices, const vector<Aresta>& arestas) {
    vector<size_t> graus(quantidadeDeVertices, 0);
    set<pair<size_t, size_t>> arestasVistas;
    for (const Aresta& aresta : arestas) {
        if (aresta.primeiroVertice >= quantidadeDeVertices || aresta.segundoVertice >= quantidadeDeVertices) {
            throw out_of_range("Vertice fora do intervalo na solucao");
        }
        if (aresta.primeiroVertice == aresta.segundoVertice) {
            throw invalid_argument("Lacos nao sao permitidos");
        }
        const pair<size_t, size_t> chave{min(aresta.primeiroVertice, aresta.segundoVertice),
                                         max(aresta.primeiroVertice, aresta.segundoVertice)};
        if (!arestasVistas.insert(chave).second) {
            throw invalid_argument("Aresta repetida");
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
    const size_t folhas = contarFolhas(grafo.quantidadeDeVertices(), arestas);

    for (const Aresta& aresta : arestas) {
        const vector<size_t>& vizinhos = grafo.vizinhosDoVertice(aresta.primeiroVertice);
        if (find(vizinhos.begin(), vizinhos.end(), aresta.segundoVertice) == vizinhos.end()) {
            throw invalid_argument("Aresta inexistente no grafo: " + grafo.vertice(aresta.primeiroVertice).rotulo
                + " " + grafo.vertice(aresta.segundoVertice).rotulo);
        }
    }

    ostringstream saida;
    saida << "Folhas: " << folhas << '\n';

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
