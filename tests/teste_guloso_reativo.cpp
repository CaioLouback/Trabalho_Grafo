#include "algoritmos/guloso.hpp"
#include "algoritmos/guloso_reativo.hpp"
#include "contagem/contagem.hpp"
#include "grafo/leitor_metis.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

void conferir(bool condicao, const char* mensagem) {
    if (!condicao) {
        cerr << mensagem << '\n';
        exit(EXIT_FAILURE);
    }
}

template <typename Operacao>
void conferirArgumentoInvalido(Operacao operacao, const char* mensagem) {
    try {
        operacao();
    } catch (const invalid_argument&) {
        return;
    }
    conferir(false, mensagem);
}

bool arestasIguais(const vector<Aresta>& primeiras, const vector<Aresta>& segundas) {
    if (primeiras.size() != segundas.size()) {
        return false;
    }
    for (size_t indice = 0; indice < primeiras.size(); ++indice) {
        if (primeiras[indice].primeiroVertice != segundas[indice].primeiroVertice ||
            primeiras[indice].segundoVertice != segundas[indice].segundoVertice) {
            return false;
        }
    }
    return true;
}

bool arestaExisteNoGrafo(const Grafo& grafo, Aresta aresta) {
    const auto& vizinhos = grafo.vizinhosDoVertice(aresta.primeiroVertice);
    return find(vizinhos.begin(), vizinhos.end(), aresta.segundoVertice) != vizinhos.end();
}

void conferirArvoreGeradoraValida(const Grafo& grafo, const vector<Aresta>& arestas) {
    const size_t total = grafo.quantidadeDeVertices();
    conferir(total > 0, "Grafo vazio nao possui arvore");
    conferir(arestas.size() == total - 1, "Quantidade de arestas diferente de n - 1");

    vector<vector<size_t>> adjacencias(total);
    for (Aresta aresta : arestas) {
        conferir(aresta.primeiroVertice < total && aresta.segundoVertice < total, "Vertice fora do intervalo");
        conferir(aresta.primeiroVertice != aresta.segundoVertice, "Aresta com laco");
        conferir(arestaExisteNoGrafo(grafo, aresta), "Aresta ausente do grafo");
        adjacencias[aresta.primeiroVertice].push_back(aresta.segundoVertice);
        adjacencias[aresta.segundoVertice].push_back(aresta.primeiroVertice);
    }

    vector<bool> visitados(total, false);
    queue<size_t> fila;
    visitados[0] = true;
    fila.push(0);
    size_t alcancados = 1;
    while (!fila.empty()) {
        const size_t atual = fila.front();
        fila.pop();
        for (size_t vizinho : adjacencias[atual]) {
            if (!visitados[vizinho]) {
                visitados[vizinho] = true;
                ++alcancados;
                fila.push(vizinho);
            }
        }
    }
    conferir(alcancados == total, "Arvore gerada nao conecta todos os vertices");
}

void conferirDistribuicaoValida(const vector<double>& probabilidades, size_t quantidadeEsperada) {
    conferir(probabilidades.size() == quantidadeEsperada, "Tamanho da distribuicao incorreto");
    double soma = 0.0;
    for (double probabilidade : probabilidades) {
        conferir(isfinite(probabilidade) && probabilidade >= 0.0 && probabilidade <= 1.0,
            "Probabilidade fora do intervalo");
        soma += probabilidade;
    }
    conferir(fabs(soma - 1.0) < 1e-9, "Probabilidades nao somam 1");
}

Grafo criarGrafoArmadilhaGulosa() {
    Grafo grafo(8);
    const vector<Aresta> arestas{
        {0, 1}, {0, 2}, {0, 4}, {0, 5}, {0, 7},
        {6, 1}, {6, 2}, {6, 3}, {6, 7},
        {7, 4}, {7, 5}
    };
    for (Aresta aresta : arestas) {
        grafo.adicionarAresta(aresta);
    }
    return grafo;
}

int main() {
    const vector<string> caminhos{
        "tests/instancias/desempate.graph",
        "tests/instancias/caminho4.graph",
        "tests/instancias/estrela5.graph",
        "tests/instancias/ciclo4.graph",
        "tests/instancias/k4.graph",
        "tests/instancias/vertice_unico.graph"
    };

    const vector<double> alfasPadrao{0.1, 0.3, 0.5, 0.8};
    for (const string& caminho : caminhos) {
        const Grafo grafo = lerGrafoMetis(caminho);
        const auto deterministica = construirArvoreGulosa(grafo);
        const auto resultadoZero = executarGulosoReativo(grafo, {0.0}, 10, 5, 77);
        conferir(arestasIguais(deterministica, resultadoZero.arestas),
            "Reativo com lista {0.0} divergiu do deterministico");
        conferir(resultadoZero.melhorAlfa == 0.0, "Melhor alfa deveria ser 0.0");
        conferirDistribuicaoValida(resultadoZero.probabilidadesFinais, 1);

        const auto resultado = executarGulosoReativo(grafo, alfasPadrao, 300, 30, 42);
        conferirArvoreGeradoraValida(grafo, resultado.arestas);
        conferirDistribuicaoValida(resultado.probabilidadesFinais, alfasPadrao.size());
        conferir(find(alfasPadrao.begin(), alfasPadrao.end(), resultado.melhorAlfa) != alfasPadrao.end(),
            "Melhor alfa ausente da lista fornecida");
        const double folhasDaMelhor = static_cast<double>(
            contarFolhas(grafo.quantidadeDeVertices(), resultado.arestas));
        conferir(resultado.mediaDasFolhas >= 0.0 && resultado.mediaDasFolhas <= folhasDaMelhor + 1e-9,
            "Media das folhas fora do intervalo esperado");
    }

    const Grafo desempate = lerGrafoMetis("tests/instancias/desempate.graph");
    const auto primeiraExecucao = executarGulosoReativo(desempate, {0.1, 0.3, 0.5}, 90, 30, 2026);
    const auto segundaExecucao = executarGulosoReativo(desempate, {0.1, 0.3, 0.5}, 90, 30, 2026);
    conferir(arestasIguais(primeiraExecucao.arestas, segundaExecucao.arestas),
        "Mesma semente gerou arvores diferentes no reativo");
    conferir(primeiraExecucao.melhorAlfa == segundaExecucao.melhorAlfa,
        "Mesma semente gerou melhorAlfa diferente");
    conferir(primeiraExecucao.probabilidadesFinais == segundaExecucao.probabilidadesFinais,
        "Mesma semente gerou probabilidades finais diferentes");
    conferir(primeiraExecucao.mediaDasFolhas == segundaExecucao.mediaDasFolhas,
        "Mesma semente gerou media diferente");

    const auto atalhoArestas = construirArvoreGulosaReativa(desempate, {0.1, 0.3, 0.5}, 90, 30, 2026);
    conferir(arestasIguais(primeiraExecucao.arestas, atalhoArestas),
        "construirArvoreGulosaReativa divergiu de executarGulosoReativo");

    const Grafo armadilha = criarGrafoArmadilhaGulosa();
    const auto resultadoArmadilha = executarGulosoReativo(armadilha, {0.0, 0.5}, 300, 30, 42);
    conferirArvoreGeradoraValida(armadilha, resultadoArmadilha.arestas);
    conferirDistribuicaoValida(resultadoArmadilha.probabilidadesFinais, 2);
    conferir(contarFolhas(armadilha.quantidadeDeVertices(), resultadoArmadilha.arestas) == 6,
        "Reativo deveria atingir 6 folhas na armadilha");
    conferir(resultadoArmadilha.melhorAlfa == 0.5, "Melhor alfa na armadilha deveria ser 0.5");
    conferir(resultadoArmadilha.probabilidadesFinais[1] > resultadoArmadilha.probabilidadesFinais[0],
        "Probabilidade de alfa 0.5 deveria superar a de alfa 0.0 apos atualizacoes por bloco");

    const Grafo unico = lerGrafoMetis("tests/instancias/vertice_unico.graph");
    const auto resultadoUnico = executarGulosoReativo(unico, {0.0, 0.5, 1.0}, 60, 30, 12);
    conferir(resultadoUnico.arestas.empty(), "Vertice unico deveria gerar lista vazia");
    conferir(resultadoUnico.mediaDasFolhas == 0.0, "Media do vertice unico deveria ser 0");
    conferirDistribuicaoValida(resultadoUnico.probabilidadesFinais, 3);
    for (double probabilidade : resultadoUnico.probabilidadesFinais) {
        conferir(fabs(probabilidade - (1.0 / 3.0)) < 1e-9,
            "Probabilidades do vertice unico deveriam permanecer uniformes");
    }

    const auto semAtualizacao = executarGulosoReativo(desempate, {0.2, 0.6}, 5, 10, 9);
    conferirDistribuicaoValida(semAtualizacao.probabilidadesFinais, 2);
    conferir(fabs(semAtualizacao.probabilidadesFinais[0] - 0.5) < 1e-9 &&
        fabs(semAtualizacao.probabilidadesFinais[1] - 0.5) < 1e-9,
        "Sem completar um bloco as probabilidades deveriam permanecer uniformes");

    const double infinito = numeric_limits<double>::infinity();
    const double naoNumero = numeric_limits<double>::quiet_NaN();
    conferirArgumentoInvalido([&] { executarGulosoReativo(desempate, {}, 10, 5, 1); },
        "Lista de alfas vazia aceita");
    conferirArgumentoInvalido([&] { construirArvoreGulosaReativa(desempate, {}, 10, 5, 1); },
        "Lista de alfas vazia aceita no atalho");
    for (double alfaInvalido : {-0.01, 1.01, infinito, -infinito, naoNumero}) {
        conferirArgumentoInvalido([&] { executarGulosoReativo(desempate, {0.2, alfaInvalido}, 10, 5, 1); },
            "Alfa invalido aceito no reativo");
    }
    conferirArgumentoInvalido([&] { executarGulosoReativo(desempate, {0.2, 0.5}, 0, 5, 1); },
        "Zero iteracoes aceito no reativo");
    conferirArgumentoInvalido([&] { executarGulosoReativo(desempate, {0.2, 0.5}, 10, 0, 1); },
        "Bloco zero aceito no reativo");
    conferirArgumentoInvalido([&] { executarGulosoReativo(Grafo(0), {0.2, 0.5}, 10, 5, 1); },
        "Grafo vazio aceito no reativo");
    conferirArgumentoInvalido([&] { executarGulosoReativo(Grafo(2), {0.2, 0.5}, 10, 5, 1); },
        "Grafo desconexo aceito no reativo");

    cout << "teste_guloso_reativo: ok\n";
}
