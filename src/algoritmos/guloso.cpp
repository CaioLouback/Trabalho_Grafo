#include "guloso.hpp"
#include "arvore_parcial.hpp"

#include <stdexcept>

using namespace std;

namespace {
bool temPreferencia(const Grafo& grafo, size_t candidato, size_t escolhido,
    size_t pontuacaoDoCandidato, size_t pontuacaoDoEscolhido) {
    if (pontuacaoDoCandidato != pontuacaoDoEscolhido) {
        return pontuacaoDoCandidato > pontuacaoDoEscolhido;
    }
    return grafo.vertice(candidato).rotulo < grafo.vertice(escolhido).rotulo;
}

size_t escolherVerticeInicial(const Grafo& grafo) {
    size_t escolhido = 0;
    for (size_t candidato = 1; candidato < grafo.quantidadeDeVertices(); ++candidato) {
        if (temPreferencia(grafo, candidato, escolhido,
            grafo.grauDoVertice(candidato), grafo.grauDoVertice(escolhido))) {
            escolhido = candidato;
        }
    }
    return escolhido;
}

size_t escolherProximaExpansao(const Grafo& grafo, const ArvoreParcial& arvore) {
    const auto candidatos = arvore.candidatos();
    if (candidatos.empty()) {
        throw invalid_argument("Grafo desconexo: nao ha candidato para expansao");
    }
    size_t escolhido = candidatos.front();
    for (size_t candidato : candidatos) {
        if (temPreferencia(grafo, candidato, escolhido,
            arvore.quantidadeDeVizinhosExternos(candidato), arvore.quantidadeDeVizinhosExternos(escolhido))) {
            escolhido = candidato;
        }
    }
    return escolhido;
}
}

vector<Aresta> construirArvoreGulosa(const Grafo& grafo) {
    if (grafo.quantidadeDeVertices() == 0) {
        throw invalid_argument("O grafo deve ter pelo menos um vertice");
    }

    ArvoreParcial arvore(grafo, escolherVerticeInicial(grafo));
    while (!arvore.completa()) {
        arvore.expandir(escolherProximaExpansao(grafo, arvore));
    }
    return arvore.arestas();
}
