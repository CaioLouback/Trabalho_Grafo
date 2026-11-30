#include "algoritmos/guloso.hpp"
#include "contagem/contagem.hpp"
#include "grafo/leitor_metis.hpp"

#include <cstring>
#include <exception>
#include <iostream>

using namespace std;

int main(int quantidadeDeArgumentos, char* argumentos[]) {
    if (quantidadeDeArgumentos == 1) {
        cout << "Arvore geradora com maximo de folhas\n";
        return 0;
    }
    const char* primeiroArgumento = argumentos[1];
    const bool modoLeitura = quantidadeDeArgumentos == 2 && strncmp(primeiroArgumento, "--", 2) != 0;
    const bool modoGuloso = quantidadeDeArgumentos == 3 && strcmp(primeiroArgumento, "--guloso") == 0
        && strncmp(argumentos[2], "--", 2) != 0;
    if (!modoLeitura && !modoGuloso) {
        cerr << "Uso: " << argumentos[0] << " [--guloso] arquivo.graph\n";
        return 1;
    }

    try {
        const Grafo grafo = lerGrafoMetis(argumentos[modoGuloso ? 2 : 1]);
        if (modoGuloso) {
            cout << formatarSolucao(grafo, construirArvoreGulosa(grafo));
        } else {
            cout << "Vertices: " << grafo.quantidadeDeVertices() << '\n';
            cout << "Arestas: " << grafo.quantidadeDeArestas() << '\n';
        }
    } catch (const exception& erro) {
        cerr << erro.what() << '\n';
        return 1;
    }
    return 0;
}
