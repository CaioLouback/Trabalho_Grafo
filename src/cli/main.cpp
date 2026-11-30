#include "algoritmos/guloso.hpp"
#include "algoritmos/guloso_randomizado.hpp"
#include "algoritmos/guloso_reativo.hpp"
#include "contagem/contagem.hpp"
#include "contagem/verificador.hpp"
#include "grafo/leitor_metis.hpp"

#include <cctype>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>
#include <iostream>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

namespace {
bool ehOpcao(const char* argumento) {
    return strncmp(argumento, "--", 2) == 0;
}

bool apenasDigitos(const char* texto) {
    if (texto == nullptr || texto[0] == '\0') {
        return false;
    }
    for (size_t indice = 0; texto[indice] != '\0'; ++indice) {
        if (!isdigit(static_cast<unsigned char>(texto[indice]))) {
            return false;
        }
    }
    return true;
}

size_t lerInteiroPositivo(const char* texto, const char* mensagemDeErro) {
    if (!apenasDigitos(texto)) {
        throw invalid_argument(mensagemDeErro);
    }
    istringstream fluxo(texto);
    fluxo.imbue(locale::classic());
    size_t valor = 0;
    if (!(fluxo >> valor) || !fluxo.eof() || valor == 0) {
        throw invalid_argument(mensagemDeErro);
    }
    return valor;
}

uint64_t lerSemente(const char* texto) {
    if (!apenasDigitos(texto)) {
        throw invalid_argument("Semente invalida");
    }
    istringstream fluxo(texto);
    fluxo.imbue(locale::classic());
    uint64_t semente = 0;
    if (!(fluxo >> semente) || !fluxo.eof()) {
        throw invalid_argument("Semente invalida");
    }
    return semente;
}

double lerAlfa(const string& texto) {
    if (texto.empty()) {
        throw invalid_argument("O parametro alfa deve estar entre 0 e 1");
    }
    for (char caractere : texto) {
        if (isspace(static_cast<unsigned char>(caractere))) {
            throw invalid_argument("O parametro alfa deve estar entre 0 e 1");
        }
    }
    istringstream fluxo(texto);
    fluxo.imbue(locale::classic());
    double alfa = 0.0;
    if (!(fluxo >> alfa) || !fluxo.eof() || !isfinite(alfa) || alfa < 0.0 || alfa > 1.0) {
        throw invalid_argument("O parametro alfa deve estar entre 0 e 1");
    }
    return alfa;
}

vector<double> lerListaDeAlfas(const char* texto) {
    if (texto == nullptr || texto[0] == '\0') {
        throw invalid_argument("A lista de valores de alfa nao pode estar vazia");
    }
    const string entrada(texto);
    vector<double> alfas;
    size_t inicio = 0;
    while (inicio <= entrada.size()) {
        const size_t virgula = entrada.find(',', inicio);
        const size_t fim = virgula == string::npos ? entrada.size() : virgula;
        if (fim == inicio) {
            throw invalid_argument("Lista de valores de alfa invalida");
        }
        alfas.push_back(lerAlfa(entrada.substr(inicio, fim - inicio)));
        if (virgula == string::npos) {
            break;
        }
        inicio = virgula + 1;
    }
    return alfas;
}

uint64_t gerarSementePorDataHora() {
    const auto agora = chrono::system_clock::now().time_since_epoch();
    const auto microssegundos = chrono::duration_cast<chrono::microseconds>(agora).count();
    return static_cast<uint64_t>(microssegundos > 0 ? microssegundos : 1);
}

void imprimirUso(const char* programa) {
    cerr << "Uso: " << programa << " [--guloso] arquivo.graph\n"
         << "     " << programa << " --randomizado <alfa> <iteracoes> [semente] arquivo.graph\n"
         << "     " << programa << " --reativo <alfas> <iteracoes> <bloco> [semente] arquivo.graph\n";
}

void validarEImprimirSolucao(const Grafo& grafo, const vector<Aresta>& arestas) {
    const size_t folhas = contarFolhas(grafo.quantidadeDeVertices(), arestas);
    verificarSolucao(grafo, arestas, folhas);
    cout << formatarSolucao(grafo, arestas);
}
}

int main(int quantidadeDeArgumentos, char* argumentos[]) {
    if (quantidadeDeArgumentos == 1) {
        cout << "Arvore geradora com maximo de folhas\n";
        return 0;
    }

    const char* primeiroArgumento = argumentos[1];
    const bool modoLeitura = quantidadeDeArgumentos == 2 && !ehOpcao(primeiroArgumento);
    const bool modoGuloso = quantidadeDeArgumentos == 3
        && strcmp(primeiroArgumento, "--guloso") == 0
        && !ehOpcao(argumentos[2]);
    const bool modoRandomizado = (quantidadeDeArgumentos == 5 || quantidadeDeArgumentos == 6)
        && strcmp(primeiroArgumento, "--randomizado") == 0
        && !ehOpcao(argumentos[quantidadeDeArgumentos - 1]);
    const bool modoReativo = (quantidadeDeArgumentos == 6 || quantidadeDeArgumentos == 7)
        && strcmp(primeiroArgumento, "--reativo") == 0
        && !ehOpcao(argumentos[quantidadeDeArgumentos - 1]);

    if (!modoLeitura && !modoGuloso && !modoRandomizado && !modoReativo) {
        imprimirUso(argumentos[0]);
        return 1;
    }

    try {
        if (modoLeitura) {
            const Grafo grafo = lerGrafoMetis(argumentos[1]);
            cout << "Vertices: " << grafo.quantidadeDeVertices() << '\n';
            cout << "Arestas: " << grafo.quantidadeDeArestas() << '\n';
            return 0;
        }

        if (modoGuloso) {
            const Grafo grafo = lerGrafoMetis(argumentos[2]);
            const vector<Aresta> arestas = construirArvoreGulosa(grafo);
            validarEImprimirSolucao(grafo, arestas);
            return 0;
        }

        if (modoRandomizado) {
            const double alfa = lerAlfa(argumentos[2]);
            const size_t iteracoes = lerInteiroPositivo(
                argumentos[3], "A quantidade de iteracoes deve ser pelo menos 1");
            const uint64_t semente = quantidadeDeArgumentos == 6
                ? lerSemente(argumentos[4])
                : gerarSementePorDataHora();
            const Grafo grafo = lerGrafoMetis(argumentos[quantidadeDeArgumentos - 1]);
            const vector<Aresta> arestas = construirArvoreGulosaRandomizada(grafo, alfa, iteracoes, semente);
            cout << "Semente: " << semente << '\n';
            validarEImprimirSolucao(grafo, arestas);
            return 0;
        }

        const vector<double> alfas = lerListaDeAlfas(argumentos[2]);
        const size_t iteracoes = lerInteiroPositivo(
            argumentos[3], "A quantidade de iteracoes deve ser pelo menos 1");
        const size_t tamanhoDoBloco = lerInteiroPositivo(
            argumentos[4], "O tamanho do bloco deve ser pelo menos 1");
        const uint64_t semente = quantidadeDeArgumentos == 7
            ? lerSemente(argumentos[5])
            : gerarSementePorDataHora();
        const Grafo grafo = lerGrafoMetis(argumentos[quantidadeDeArgumentos - 1]);
        const vector<Aresta> arestas = construirArvoreGulosaReativa(
            grafo, alfas, iteracoes, tamanhoDoBloco, semente);
        cout << "Semente: " << semente << '\n';
        validarEImprimirSolucao(grafo, arestas);
    } catch (const exception& erro) {
        cerr << erro.what() << '\n';
        return 1;
    }
    return 0;
}
