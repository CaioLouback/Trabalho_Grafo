#include "guloso_randomizado.hpp"
#include "arvore_parcial.hpp"
#include "contagem/contagem.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

using namespace std;

namespace {
void validarAlfa(double alfa) {
    if (!isfinite(alfa) || alfa < 0.0 || alfa > 1.0) {
        throw invalid_argument("O parametro alfa deve estar entre 0 e 1");
    }
}

size_t tamanhoDaListaRestrita(size_t quantidadeDeCandidatos, double alfa) {
    if (quantidadeDeCandidatos <= 1 || alfa == 0.0) {
        return 1;
    }
    const double deslocamento = floor(alfa * static_cast<double>(quantidadeDeCandidatos - 1));
    const size_t limite = 1 + static_cast<size_t>(deslocamento);
    return min(quantidadeDeCandidatos, limite);
}

template <typename Pontuacao>
size_t sortearNaListaRestrita(const Grafo& grafo, vector<size_t>& candidatos,
    double alfa, mt19937_64& gerador, Pontuacao pontuar) {
    sort(candidatos.begin(), candidatos.end(), [&](size_t esquerdo, size_t direito) {
        const size_t pontuacaoEsquerda = pontuar(esquerdo);
        const size_t pontuacaoDireita = pontuar(direito);
        if (pontuacaoEsquerda != pontuacaoDireita) {
            return pontuacaoEsquerda > pontuacaoDireita;
        }
        return grafo.vertice(esquerdo).rotulo < grafo.vertice(direito).rotulo;
    });
    const size_t tamanho = tamanhoDaListaRestrita(candidatos.size(), alfa);
    uniform_int_distribution<size_t> distribuicao(0, tamanho - 1);
    return candidatos[distribuicao(gerador)];
}

size_t escolherVerticeInicialComAlfa(const Grafo& grafo, double alfa, mt19937_64& gerador) {
    vector<size_t> candidatos(grafo.quantidadeDeVertices());
    for (size_t indice = 0; indice < candidatos.size(); ++indice) {
        candidatos[indice] = indice;
    }
    return sortearNaListaRestrita(grafo, candidatos, alfa, gerador,
        [&](size_t vertice) { return grafo.grauDoVertice(vertice); });
}

size_t escolherProximaExpansaoComAlfa(const Grafo& grafo, const ArvoreParcial& arvore,
    double alfa, mt19937_64& gerador) {
    vector<size_t> candidatos = arvore.candidatos();
    if (candidatos.empty()) {
        throw invalid_argument("Grafo desconexo: nao ha candidato para expansao");
    }
    return sortearNaListaRestrita(grafo, candidatos, alfa, gerador,
        [&](size_t vertice) { return arvore.quantidadeDeVizinhosExternos(vertice); });
}
}

vector<Aresta> construirArvoreComAlfa(const Grafo& grafo, double alfa, mt19937_64& gerador) {
    if (grafo.quantidadeDeVertices() == 0) {
        throw invalid_argument("O grafo deve ter pelo menos um vertice");
    }
    validarAlfa(alfa);

    ArvoreParcial arvore(grafo, escolherVerticeInicialComAlfa(grafo, alfa, gerador));
    while (!arvore.completa()) {
        arvore.expandir(escolherProximaExpansaoComAlfa(grafo, arvore, alfa, gerador));
    }
    return arvore.arestas();
}

vector<Aresta> construirArvoreGulosaRandomizada(
    const Grafo& grafo, double alfa, size_t iteracoes, uint64_t semente) {
    if (grafo.quantidadeDeVertices() == 0) {
        throw invalid_argument("O grafo deve ter pelo menos um vertice");
    }
    validarAlfa(alfa);
    if (iteracoes == 0) {
        throw invalid_argument("A quantidade de iteracoes deve ser pelo menos 1");
    }

    mt19937_64 gerador(semente);
    vector<Aresta> melhorArvore;
    size_t melhoresFolhas = 0;

    for (size_t iteracao = 0; iteracao < iteracoes; ++iteracao) {
        vector<Aresta> arvoreAtual = construirArvoreComAlfa(grafo, alfa, gerador);
        const size_t folhasAtuais = contarFolhas(grafo.quantidadeDeVertices(), arvoreAtual);
        if (iteracao == 0 || folhasAtuais > melhoresFolhas) {
            melhoresFolhas = folhasAtuais;
            melhorArvore = move(arvoreAtual);
        }
    }
    return melhorArvore;
}
