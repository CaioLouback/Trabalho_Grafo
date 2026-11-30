#include "contagem/verificador.hpp"
#include "contagem/contagem.hpp"

#include <algorithm>
#include <exception>
#include <queue>
#include <set>
#include <stdexcept>
#include <utility>

using namespace std;

void validarArvoreGeradora(const Grafo& grafo, const vector<Aresta>& arestas) {
    const size_t totalDeVertices = grafo.quantidadeDeVertices();
    if (totalDeVertices == 0) {
        throw invalid_argument("O grafo deve ter pelo menos um vertice");
    }

    set<pair<size_t, size_t>> arestasVistas;
    vector<vector<size_t>> adjacenciasDaArvore(totalDeVertices);

    for (const Aresta& aresta : arestas) {
        if (aresta.primeiroVertice >= totalDeVertices || aresta.segundoVertice >= totalDeVertices) {
            throw out_of_range("Vertice fora do intervalo na solucao");
        }
        if (aresta.primeiroVertice == aresta.segundoVertice) {
            throw invalid_argument("Lacos nao sao permitidos na arvore");
        }
        const auto extremos = minmax(aresta.primeiroVertice, aresta.segundoVertice);
        if (!arestasVistas.emplace(extremos.first, extremos.second).second) {
            throw invalid_argument("Aresta repetida na solucao");
        }
        const auto& vizinhosNoGrafo = grafo.vizinhosDoVertice(aresta.primeiroVertice);
        if (find(vizinhosNoGrafo.begin(), vizinhosNoGrafo.end(), aresta.segundoVertice) == vizinhosNoGrafo.end()) {
            throw invalid_argument("Aresta da solucao nao pertence ao grafo");
        }
        adjacenciasDaArvore[aresta.primeiroVertice].push_back(aresta.segundoVertice);
        adjacenciasDaArvore[aresta.segundoVertice].push_back(aresta.primeiroVertice);
    }

    if (arestas.size() != totalDeVertices - 1) {
        throw invalid_argument("A arvore geradora deve ter exatamente n - 1 arestas");
    }

    vector<bool> visitados(totalDeVertices, false);
    queue<size_t> fila;
    visitados[0] = true;
    fila.push(0);
    size_t verticesAlcancados = 1;

    while (!fila.empty()) {
        const size_t verticeAtual = fila.front();
        fila.pop();
        for (size_t vizinho : adjacenciasDaArvore[verticeAtual]) {
            if (!visitados[vizinho]) {
                visitados[vizinho] = true;
                ++verticesAlcancados;
                fila.push(vizinho);
            }
        }
    }

    if (verticesAlcancados != totalDeVertices) {
        throw invalid_argument("A solucao nao e conexa ou contem ciclo");
    }
}

size_t verificarSolucao(const Grafo& grafo, const vector<Aresta>& arestas) {
    validarArvoreGeradora(grafo, arestas);
    return contarFolhas(grafo.quantidadeDeVertices(), arestas);
}

size_t verificarSolucao(
    const Grafo& grafo,
    const vector<Aresta>& arestas,
    size_t folhasReportadas) {
    const size_t folhasCalculadas = verificarSolucao(grafo, arestas);
    if (folhasCalculadas != folhasReportadas) {
        throw invalid_argument("Quantidade de folhas reportada diverge da recalculada");
    }
    return folhasCalculadas;
}

bool solucaoValida(
    const Grafo& grafo,
    const vector<Aresta>& arestas,
    size_t folhasReportadas) {
    try {
        verificarSolucao(grafo, arestas, folhasReportadas);
        return true;
    } catch (const exception&) {
        return false;
    }
}
