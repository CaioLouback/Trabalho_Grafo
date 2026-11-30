#include "algoritmos/guloso.hpp"
#include "algoritmos/guloso_randomizado.hpp"
#include "contagem/contagem.hpp"
#include "grafo/leitor_metis.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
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

    for (const string& caminho : caminhos) {
        const Grafo grafo = lerGrafoMetis(caminho);
        const auto deterministica = construirArvoreGulosa(grafo);
        const auto alfaZeroSemente1 = construirArvoreGulosaRandomizada(grafo, 0.0, 5, 11);
        const auto alfaZeroSemente2 = construirArvoreGulosaRandomizada(grafo, 0.0, 5, 999);
        conferir(arestasIguais(deterministica, alfaZeroSemente1), "Alfa zero divergiu do deterministico");
        conferir(arestasIguais(deterministica, alfaZeroSemente2), "Alfa zero variou com a semente");

        for (double alfa : {0.0, 0.25, 0.5, 1.0}) {
            const auto solucao = construirArvoreGulosaRandomizada(grafo, alfa, 30, 42);
            conferirArvoreGeradoraValida(grafo, solucao);
        }
    }

    const Grafo desempate = lerGrafoMetis("tests/instancias/desempate.graph");
    const auto primeiraExecucao = construirArvoreGulosaRandomizada(desempate, 0.5, 30, 2026);
    const auto segundaExecucao = construirArvoreGulosaRandomizada(desempate, 0.5, 30, 2026);
    conferir(arestasIguais(primeiraExecucao, segundaExecucao), "Mesma semente gerou solucoes diferentes");

    mt19937_64 geradorA(77);
    mt19937_64 geradorB(77);
    conferir(arestasIguais(
        construirArvoreComAlfa(desempate, 1.0, geradorA),
        construirArvoreComAlfa(desempate, 1.0, geradorB)),
        "Construcao unica com mesma semente divergiu");

    const Grafo armadilha = criarGrafoArmadilhaGulosa();
    const auto solucaoDeterministica = construirArvoreGulosa(armadilha);
    conferir(contarFolhas(armadilha.quantidadeDeVertices(), solucaoDeterministica) == 5,
        "Guloso deterministico deveria obter 5 folhas na armadilha");
    const auto solucaoRandomizada = construirArvoreGulosaRandomizada(armadilha, 0.5, 30, 12345);
    conferirArvoreGeradoraValida(armadilha, solucaoRandomizada);
    conferir(contarFolhas(armadilha.quantidadeDeVertices(), solucaoRandomizada) == 6,
        "Guloso randomizado deveria atingir o otimo de 6 folhas na armadilha");

    const double infinito = numeric_limits<double>::infinity();
    const double naoNumero = numeric_limits<double>::quiet_NaN();
    mt19937_64 geradorTeste(1);
    for (double alfaInvalido : {-0.01, 1.01, infinito, -infinito, naoNumero}) {
        conferirArgumentoInvalido([&] { construirArvoreComAlfa(desempate, alfaInvalido, geradorTeste); },
            "Alfa invalido aceito em construirArvoreComAlfa");
        conferirArgumentoInvalido([&] { construirArvoreGulosaRandomizada(desempate, alfaInvalido, 1, 1); },
            "Alfa invalido aceito em construirArvoreGulosaRandomizada");
    }

    conferirArgumentoInvalido([&] { construirArvoreGulosaRandomizada(desempate, 0.3, 0, 1); },
        "Zero iteracoes aceito");
    conferirArgumentoInvalido([&] { construirArvoreComAlfa(Grafo(0), 0.3, geradorTeste); },
        "Grafo vazio aceito em construirArvoreComAlfa");
    conferirArgumentoInvalido([&] { construirArvoreGulosaRandomizada(Grafo(0), 0.3, 1, 1); },
        "Grafo vazio aceito em construirArvoreGulosaRandomizada");
    conferirArgumentoInvalido([&] { construirArvoreComAlfa(Grafo(2), 0.3, geradorTeste); },
        "Grafo desconexo aceito em construirArvoreComAlfa");
    conferirArgumentoInvalido([&] { construirArvoreGulosaRandomizada(Grafo(2), 0.3, 1, 1); },
        "Grafo desconexo aceito em construirArvoreGulosaRandomizada");

    cout << "teste_guloso_randomizado: ok\n";
}
