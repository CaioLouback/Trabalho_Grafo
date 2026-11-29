#include "grafo/grafo.hpp"
#include "grafo/leitor_metis.hpp"
#include "contagem/contagem.hpp"

#include <cstdlib>
#include <iostream>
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

void conferirFolhas(size_t vertices, const vector<Aresta>& arestas, size_t esperado, const char* mensagem) {
    conferir(contarFolhas(vertices, arestas) == esperado, mensagem);
}

struct Exemplo {
    string arquivo;
    size_t vertices;
    size_t arestas;
    vector<Aresta> solucao;
    size_t folhas;
};

int main() {
    const vector<Aresta> solucaoDoExemplo{{0, 1}, {0, 2}, {0, 3}, {1, 4}, {3, 5}};

    const vector<Exemplo> exemplos{
        {"desempate", 6, 7, solucaoDoExemplo, 3},
        {"caminho4", 4, 3, {{0, 1}, {1, 2}, {2, 3}}, 2},
        {"ciclo4", 4, 4, {{0, 1}, {1, 2}, {2, 3}}, 2},
        {"estrela5", 5, 4, {{0, 1}, {0, 2}, {0, 3}, {0, 4}}, 4},
        {"k4", 4, 6, {{0, 1}, {0, 2}, {0, 3}}, 3},
    };
    for (const Exemplo& exemplo : exemplos) {
        const string caminho = "tests/instancias/" + exemplo.arquivo + ".graph";
        const Grafo grafoLido = lerGrafoMetis(caminho);
        conferir(grafoLido.quantidadeDeVertices() == exemplo.vertices, caminho.c_str());
        conferir(grafoLido.quantidadeDeArestas() == exemplo.arestas, caminho.c_str());
        conferir(contarFolhas(grafoLido.quantidadeDeVertices(), exemplo.solucao) == exemplo.folhas, caminho.c_str());
    }

    conferirFolhas(2, {{0, 1}}, 2, "Uma aresta deveria gerar 2 folhas");
    conferirFolhas(1, {}, 0, "Vertice unico nao deveria ter folhas");

    try {
        contarFolhas(3, {{0, 3}});
        conferir(false, "Vertice fora do intervalo deveria ser rejeitado");
    } catch (const out_of_range&) {
    }

    Grafo grafo(6);
    const vector<Aresta> arestasDoGrafo{{0, 1}, {0, 2}, {0, 3}, {1, 4}, {2, 4}, {3, 5}, {4, 5}};
    for (Aresta aresta : arestasDoGrafo) {
        grafo.adicionarAresta(aresta);
    }
    const string esperada =
        "Folhas: 3\n"
        "Arestas:\n"
        "A B\nA C\nA D\nB E\nD F\n"
        "Vertices:\n"
        "A 1\nB 2\nC 3\nD 4\nE 5\nF 6\n";
    conferir(formatarSolucao(grafo, solucaoDoExemplo) == esperada, "Saida do exemplo desempate incorreta");

    const Grafo grafoMaior(27);
    const string saidaMaior = formatarSolucao(grafoMaior, {{0, 26}});
    conferir(saidaMaior.find("Folhas: 2\nArestas:\nA AA\nVertices:\n") == 0, "Cabecalho da saida com rotulo AA incorreto");
    conferir(saidaMaior.size() >= 6 && saidaMaior.compare(saidaMaior.size() - 6, 6, "AA 27\n") == 0, "Ultima linha da saida incorreta");

    cout << "teste_contagem: ok\n";
}
