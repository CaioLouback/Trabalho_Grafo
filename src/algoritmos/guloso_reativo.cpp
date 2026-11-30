#include "guloso_reativo.hpp"
#include "contagem/contagem.hpp"
#include "guloso_randomizado.hpp"

#include <cmath>
#include <random>
#include <stdexcept>
#include <utility>

using namespace std;

namespace {
constexpr double EXPOENTE_REATIVO = 10.0;

void validarParametrosReativos(const Grafo& grafo, const vector<double>& alfas,
    size_t iteracoes, size_t tamanhoDoBloco) {
    if (grafo.quantidadeDeVertices() == 0) {
        throw invalid_argument("O grafo deve ter pelo menos um vertice");
    }
    if (alfas.empty()) {
        throw invalid_argument("A lista de valores de alfa nao pode estar vazia");
    }
    for (double alfa : alfas) {
        if (!isfinite(alfa) || alfa < 0.0 || alfa > 1.0) {
            throw invalid_argument("Todos os valores de alfa devem estar entre 0 e 1");
        }
    }
    if (iteracoes == 0) {
        throw invalid_argument("A quantidade de iteracoes deve ser pelo menos 1");
    }
    if (tamanhoDoBloco == 0) {
        throw invalid_argument("O tamanho do bloco deve ser pelo menos 1");
    }
}

void definirProbabilidadesUniformes(vector<double>& probabilidades) {
    const double probabilidadeUniforme = 1.0 / static_cast<double>(probabilidades.size());
    for (double& probabilidade : probabilidades) {
        probabilidade = probabilidadeUniforme;
    }
}

void atualizarProbabilidades(vector<double>& probabilidades,
    const vector<double>& somaDasFolhas, const vector<size_t>& usosPorAlfa,
    size_t melhoresFolhas) {
    if (probabilidades.size() <= 1 || melhoresFolhas == 0) {
        definirProbabilidadesUniformes(probabilidades);
        return;
    }

    vector<double> qualidades(probabilidades.size(), 0.0);
    double somaDasQualidades = 0.0;
    const double melhorObjetivo = static_cast<double>(melhoresFolhas);

    for (size_t indice = 0; indice < probabilidades.size(); ++indice) {
        if (usosPorAlfa[indice] == 0) {
            qualidades[indice] = 1.0;
        } else {
            const double mediaDoAlfa = somaDasFolhas[indice] / static_cast<double>(usosPorAlfa[indice]);
            const double razao = mediaDoAlfa / melhorObjetivo;
            qualidades[indice] = pow(razao, EXPOENTE_REATIVO);
        }
        somaDasQualidades += qualidades[indice];
    }

    if (!isfinite(somaDasQualidades) || somaDasQualidades <= 0.0) {
        definirProbabilidadesUniformes(probabilidades);
        return;
    }

    for (size_t indice = 0; indice < probabilidades.size(); ++indice) {
        probabilidades[indice] = qualidades[indice] / somaDasQualidades;
    }
}
}

ResultadoReativo executarGulosoReativo(
    const Grafo& grafo,
    const vector<double>& alfas,
    size_t iteracoes,
    size_t tamanhoDoBloco,
    uint64_t semente) {
    validarParametrosReativos(grafo, alfas, iteracoes, tamanhoDoBloco);

    mt19937_64 gerador(semente);
    vector<double> probabilidades(alfas.size(), 0.0);
    definirProbabilidadesUniformes(probabilidades);

    vector<double> somaDasFolhas(alfas.size(), 0.0);
    vector<size_t> usosPorAlfa(alfas.size(), 0);
    vector<Aresta> melhorArvore;
    size_t melhoresFolhas = 0;
    double melhorAlfa = alfas.front();
    double somaTotalDasFolhas = 0.0;

    for (size_t iteracao = 1; iteracao <= iteracoes; ++iteracao) {
        discrete_distribution<size_t> distribuicaoDeAlfas(probabilidades.begin(), probabilidades.end());
        const size_t indiceDoAlfa = distribuicaoDeAlfas(gerador);
        const double alfaEscolhido = alfas[indiceDoAlfa];

        vector<Aresta> arvoreAtual = construirArvoreComAlfa(grafo, alfaEscolhido, gerador);
        const size_t folhasAtuais = contarFolhas(grafo.quantidadeDeVertices(), arvoreAtual);

        somaDasFolhas[indiceDoAlfa] += static_cast<double>(folhasAtuais);
        ++usosPorAlfa[indiceDoAlfa];
        somaTotalDasFolhas += static_cast<double>(folhasAtuais);

        if (iteracao == 1 || folhasAtuais > melhoresFolhas) {
            melhoresFolhas = folhasAtuais;
            melhorArvore = move(arvoreAtual);
            melhorAlfa = alfaEscolhido;
        }

        if (iteracao % tamanhoDoBloco == 0) {
            atualizarProbabilidades(probabilidades, somaDasFolhas, usosPorAlfa, melhoresFolhas);
        }
    }

    const double mediaDasFolhas = somaTotalDasFolhas / static_cast<double>(iteracoes);
    return {move(melhorArvore), melhorAlfa, move(probabilidades), mediaDasFolhas};
}

vector<Aresta> construirArvoreGulosaReativa(
    const Grafo& grafo,
    const vector<double>& alfas,
    size_t iteracoes,
    size_t tamanhoDoBloco,
    uint64_t semente) {
    return executarGulosoReativo(grafo, alfas, iteracoes, tamanhoDoBloco, semente).arestas;
}
