#include "algoritmos/guloso.hpp"
#include "algoritmos/guloso_randomizado.hpp"
#include "algoritmos/guloso_reativo.hpp"
#include "contagem/contagem.hpp"
#include "contagem/registro_csv.hpp"
#include "contagem/verificador.hpp"
#include "grafo/leitor_metis.hpp"

#include <cctype>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <exception>
#include <iomanip>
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

string formatarAlfaParaCsv(double alfa) {
    ostringstream fluxo;
    fluxo.imbue(locale::classic());
    fluxo << defaultfloat << setprecision(6) << alfa;
    return fluxo.str();
}

string formatarListaDeAlfasParaCsv(const vector<double>& alfas) {
    ostringstream fluxo;
    for (size_t indice = 0; indice < alfas.size(); ++indice) {
        if (indice > 0) {
            fluxo << ';';
        }
        fluxo << formatarAlfaParaCsv(alfas[indice]);
    }
    return fluxo.str();
}

uint64_t gerarSementePorDataHora() {
    const auto agora = chrono::system_clock::now().time_since_epoch();
    const auto microssegundos = chrono::duration_cast<chrono::microseconds>(agora).count();
    return static_cast<uint64_t>(microssegundos > 0 ? microssegundos : 1);
}

void imprimirUso(const char* programa) {
    cerr << "Uso: " << programa << " [--guloso] arquivo.graph\n"
         << "     " << programa << " [--csv arquivo.csv] --guloso arquivo.graph\n"
         << "     " << programa << " [--csv arquivo.csv] --randomizado <alfa> <iteracoes> [semente] arquivo.graph\n"
         << "     " << programa << " [--csv arquivo.csv] --reativo <alfas> <iteracoes> <bloco> [semente] arquivo.graph\n";
}

size_t validarSolucaoConstruida(const Grafo& grafo, const vector<Aresta>& arestas) {
    const size_t folhas = contarFolhas(grafo.quantidadeDeVertices(), arestas);
    verificarSolucao(grafo, arestas, folhas);
    return folhas;
}
}

int main(int quantidadeDeArgumentos, char* argumentos[]) {
    if (quantidadeDeArgumentos == 1) {
        cout << "Arvore geradora com maximo de folhas\n";
        return 0;
    }

    string caminhoCsv;
    int deslocamento = 0;
    if (quantidadeDeArgumentos >= 2 && strcmp(argumentos[1], "--csv") == 0) {
        if (quantidadeDeArgumentos < 5 || ehOpcao(argumentos[2]) || argumentos[2][0] == '\0') {
            imprimirUso(argumentos[0]);
            return 1;
        }
        caminhoCsv = argumentos[2];
        deslocamento = 2;
    }

    const int quantidadeRestante = quantidadeDeArgumentos - deslocamento;
    char** argumentosRestantes = argumentos + deslocamento;
    const char* primeiroArgumento = argumentosRestantes[1];

    const bool modoLeitura = caminhoCsv.empty() && quantidadeRestante == 2 && !ehOpcao(primeiroArgumento);
    const bool modoGuloso = quantidadeRestante == 3
        && strcmp(primeiroArgumento, "--guloso") == 0
        && !ehOpcao(argumentosRestantes[2]);
    const bool modoRandomizado = (quantidadeRestante == 5 || quantidadeRestante == 6)
        && strcmp(primeiroArgumento, "--randomizado") == 0
        && !ehOpcao(argumentosRestantes[quantidadeRestante - 1]);
    const bool modoReativo = (quantidadeRestante == 6 || quantidadeRestante == 7)
        && strcmp(primeiroArgumento, "--reativo") == 0
        && !ehOpcao(argumentosRestantes[quantidadeRestante - 1]);

    if (!modoLeitura && !modoGuloso && !modoRandomizado && !modoReativo) {
        imprimirUso(argumentos[0]);
        return 1;
    }

    try {
        if (modoLeitura) {
            const Grafo grafo = lerGrafoMetis(argumentosRestantes[1]);
            cout << "Vertices: " << grafo.quantidadeDeVertices() << '\n';
            cout << "Arestas: " << grafo.quantidadeDeArestas() << '\n';
            return 0;
        }

        if (modoGuloso) {
            const string caminhoInstancia = argumentosRestantes[2];
            const Grafo grafo = lerGrafoMetis(caminhoInstancia);
            const auto inicio = chrono::steady_clock::now();
            const vector<Aresta> arestas = construirArvoreGulosa(grafo);
            const auto fim = chrono::steady_clock::now();
            const double tempoSegundos = chrono::duration<double>(fim - inicio).count();
            const size_t folhas = validarSolucaoConstruida(grafo, arestas);

            if (!caminhoCsv.empty()) {
                RegistroExecucaoCsv registro;
                registro.dataHora = obterDataHoraIsoAtual();
                registro.instancia = caminhoInstancia;
                registro.vertices = grafo.quantidadeDeVertices();
                registro.arestas = grafo.quantidadeDeArestas();
                registro.algoritmo = "guloso";
                registro.tempoSegundos = tempoSegundos;
                registro.melhorFolhas = folhas;
                registrarExecucaoCsv(caminhoCsv, registro);
            }

            cout << formatarSolucao(grafo, arestas);
            return 0;
        }

        if (modoRandomizado) {
            const double alfa = lerAlfa(argumentosRestantes[2]);
            const size_t iteracoes = lerInteiroPositivo(
                argumentosRestantes[3], "A quantidade de iteracoes deve ser pelo menos 1");
            const uint64_t semente = quantidadeRestante == 6
                ? lerSemente(argumentosRestantes[4])
                : gerarSementePorDataHora();
            const string caminhoInstancia = argumentosRestantes[quantidadeRestante - 1];
            const Grafo grafo = lerGrafoMetis(caminhoInstancia);

            const auto inicio = chrono::steady_clock::now();
            const ResultadoRandomizado resultado = executarGulosoRandomizado(grafo, alfa, iteracoes, semente);
            const auto fim = chrono::steady_clock::now();
            const double tempoSegundos = chrono::duration<double>(fim - inicio).count();
            const size_t folhas = validarSolucaoConstruida(grafo, resultado.arestas);

            if (!caminhoCsv.empty()) {
                RegistroExecucaoCsv registro;
                registro.dataHora = obterDataHoraIsoAtual();
                registro.instancia = caminhoInstancia;
                registro.vertices = grafo.quantidadeDeVertices();
                registro.arestas = grafo.quantidadeDeArestas();
                registro.algoritmo = "randomizado";
                registro.alfa = formatarAlfaParaCsv(alfa);
                registro.iteracoes = iteracoes;
                registro.semente = semente;
                registro.temSemente = true;
                registro.tempoSegundos = tempoSegundos;
                registro.melhorFolhas = folhas;
                registro.mediaDasFolhas = resultado.mediaDasFolhas;
                registro.temMediaDasFolhas = true;
                registrarExecucaoCsv(caminhoCsv, registro);
            }

            cout << "Semente: " << semente << '\n';
            cout << formatarSolucao(grafo, resultado.arestas);
            return 0;
        }

        const vector<double> alfas = lerListaDeAlfas(argumentosRestantes[2]);
        const size_t iteracoes = lerInteiroPositivo(
            argumentosRestantes[3], "A quantidade de iteracoes deve ser pelo menos 1");
        const size_t tamanhoDoBloco = lerInteiroPositivo(
            argumentosRestantes[4], "O tamanho do bloco deve ser pelo menos 1");
        const uint64_t semente = quantidadeRestante == 7
            ? lerSemente(argumentosRestantes[5])
            : gerarSementePorDataHora();
        const string caminhoInstancia = argumentosRestantes[quantidadeRestante - 1];
        const Grafo grafo = lerGrafoMetis(caminhoInstancia);

        const auto inicio = chrono::steady_clock::now();
        const ResultadoReativo resultado = executarGulosoReativo(
            grafo, alfas, iteracoes, tamanhoDoBloco, semente);
        const auto fim = chrono::steady_clock::now();
        const double tempoSegundos = chrono::duration<double>(fim - inicio).count();
        const size_t folhas = validarSolucaoConstruida(grafo, resultado.arestas);

        if (!caminhoCsv.empty()) {
            RegistroExecucaoCsv registro;
            registro.dataHora = obterDataHoraIsoAtual();
            registro.instancia = caminhoInstancia;
            registro.vertices = grafo.quantidadeDeVertices();
            registro.arestas = grafo.quantidadeDeArestas();
            registro.algoritmo = "reativo";
            registro.alfa = formatarListaDeAlfasParaCsv(alfas);
            registro.iteracoes = iteracoes;
            registro.tamanhoDoBloco = tamanhoDoBloco;
            registro.semente = semente;
            registro.temSemente = true;
            registro.tempoSegundos = tempoSegundos;
            registro.melhorFolhas = folhas;
            registro.melhorAlfa = resultado.melhorAlfa;
            registro.temMelhorAlfa = true;
            registro.mediaDasFolhas = resultado.mediaDasFolhas;
            registro.temMediaDasFolhas = true;
            registrarExecucaoCsv(caminhoCsv, registro);
        }

        cout << "Semente: " << semente << '\n';
        cout << formatarSolucao(grafo, resultado.arestas);
    } catch (const exception& erro) {
        cerr << erro.what() << '\n';
        return 1;
    }
    return 0;
}
