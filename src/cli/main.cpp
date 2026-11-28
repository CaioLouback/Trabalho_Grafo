#include "grafo/leitor_metis.hpp"

#include <exception>
#include <iostream>

using namespace std;

int main(int quantidadeDeArgumentos, char* argumentos[]) {
    if (quantidadeDeArgumentos == 1) {
        cout << "Arvore geradora com maximo de folhas\n";
        return 0;
    }
    if (quantidadeDeArgumentos != 2) {
        cerr << "Uso: " << argumentos[0] << " arquivo.graph\n";
        return 1;
    }

    try {
        const Grafo grafo = lerGrafoMetis(argumentos[1]);
        cout << "Vertices: " << grafo.quantidadeDeVertices() << '\n';
        cout << "Arestas: " << grafo.quantidadeDeArestas() << '\n';
    } catch (const exception& erro) {
        cerr << erro.what() << '\n';
        return 1;
    }
    return 0;
}
