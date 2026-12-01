#include "guloso_randomizado.hpp"
#include "arvore_parcial.hpp"
#include "contagem/contagem.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

using namespace std;

namespace {
struct Candidato {
    size_t vertice;
    size_t pontuacao;
};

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

size_t sortearNaListaRestrita(const Grafo& grafo, vector<Candidato>& candidatos,
    double alfa, mt19937_64& gerador) {
    sort(candidatos.begin(), candidatos.end(), [&](Candidato esquerdo, Candidato direito) {
        if (esquerdo.pontuacao != direito.pontuacao) {
            return esquerdo.pontuacao > direito.pontuacao;
        }
        return grafo.vertice(esquerdo.vertice).rotulo < grafo.vertice(direito.vertice).rotulo;
    });
    const size_t tamanho = tamanhoDaListaRestrita(candidatos.size(), alfa);
    uniform_int_distribution<size_t> distribuicao(0, tamanho - 1);
    return candidatos[distribuicao(gerador)].vertice;
}

size_t escolherVerticeInicialComAlfa(const Grafo& grafo, double alfa, mt19937_64& gerador) {
    vector<Candidato> candidatos;
    candidatos.reserve(grafo.quantidadeDeVertices());
    for (size_t vertice = 0; vertice < grafo.quantidadeDeVertices(); ++vertice) {
        candidatos.push_back({vertice, grafo.grauDoVertice(vertice)});
    }
    return sortearNaListaRestrita(grafo, candidatos, alfa, gerador);
}

size_t escolherProximaExpansaoComAlfa(const Grafo& grafo, const ArvoreParcial& arvore,
    double alfa, mt19937_64& gerador) {
    const vector<size_t> verticesCandidatos = arvore.candidatos();
    if (verticesCandidatos.empty()) {
        throw invalid_argument("Grafo desconexo: nao ha candidato para expansao");
    }
    vector<Candidato> candidatos;
    candidatos.reserve(verticesCandidatos.size());
    for (size_t vertice : verticesCandidatos) {
        candidatos.push_back({vertice, arvore.quantidadeDeVizinhosExternos(vertice)});
    }
    return sortearNaListaRestrita(grafo, candidatos, alfa, gerador);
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

ResultadoRandomizado executarGulosoRandomizado(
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
    double somaDasFolhas = 0.0;

    for (size_t iteracao = 0; iteracao < iteracoes; ++iteracao) {
        vector<Aresta> arvoreAtual = construirArvoreComAlfa(grafo, alfa, gerador);
        const size_t folhasAtuais = contarFolhas(grafo.quantidadeDeVertices(), arvoreAtual);
        somaDasFolhas += static_cast<double>(folhasAtuais);
        if (iteracao == 0 || folhasAtuais > melhoresFolhas) {
            melhoresFolhas = folhasAtuais;
            melhorArvore = move(arvoreAtual);
        }
    }
    const double mediaDasFolhas = somaDasFolhas / static_cast<double>(iteracoes);
    return {move(melhorArvore), mediaDasFolhas};
}

vector<Aresta> construirArvoreGulosaRandomizada(
    const Grafo& grafo, double alfa, size_t iteracoes, uint64_t semente) {
    return executarGulosoRandomizado(grafo, alfa, iteracoes, semente).arestas;
}
