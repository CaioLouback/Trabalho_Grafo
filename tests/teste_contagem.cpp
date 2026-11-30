#include "grafo/grafo.hpp"
#include "grafo/leitor_metis.hpp"
#include "contagem/contagem.hpp"

#include <algorithm>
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

template <typename Excecao, typename Operacao>
void conferirExcecao(Operacao operacao, const char* mensagem) {
    try {
        operacao();
    } catch (const Excecao&) {
        return;
    }
    conferir(false, mensagem);
}

struct Exemplo {
    string arquivo;
    vector<vector<size_t>> adjacencias;
    size_t arestas;
    vector<Aresta> solucao;
    size_t folhas;
};

int main() {
    const vector<Aresta> solucaoDoExemplo{{0, 1}, {0, 2}, {0, 3}, {1, 4}, {3, 5}};

    const vector<Exemplo> exemplos{
        {"desempate", {{1, 2, 3}, {0, 4}, {0, 4}, {0, 5}, {1, 2, 5}, {3, 4}}, 7, solucaoDoExemplo, 3},
        {"caminho4", {{1}, {0, 2}, {1, 3}, {2}}, 3, {{0, 1}, {1, 2}, {2, 3}}, 2},
        {"ciclo4", {{1, 3}, {0, 2}, {1, 3}, {0, 2}}, 4, {{0, 1}, {1, 2}, {2, 3}}, 2},
        {"estrela5", {{1, 2, 3, 4}, {0}, {0}, {0}, {0}}, 4, {{0, 1}, {0, 2}, {0, 3}, {0, 4}}, 4},
        {"k4", {{1, 2, 3}, {0, 2, 3}, {0, 1, 3}, {0, 1, 2}}, 6, {{0, 1}, {0, 2}, {0, 3}}, 3},
    };
    for (const Exemplo& exemplo : exemplos) {
        const string caminho = "tests/instancias/" + exemplo.arquivo + ".graph";
        const Grafo grafoLido = lerGrafoMetis(caminho);
        conferir(grafoLido.quantidadeDeVertices() == exemplo.adjacencias.size(), caminho.c_str());
        conferir(grafoLido.quantidadeDeArestas() == exemplo.arestas, caminho.c_str());
        for (size_t indice = 0; indice < exemplo.adjacencias.size(); ++indice) {
            const auto& vizinhos = grafoLido.vizinhosDoVertice(indice);
            const auto& esperados = exemplo.adjacencias[indice];
            conferir(is_permutation(vizinhos.begin(), vizinhos.end(), esperados.begin(), esperados.end()),
                (caminho + ": adjacencia incorreta no vertice " + to_string(indice + 1)).c_str());
        }
        for (const Aresta& aresta : exemplo.solucao) {
            const auto& vizinhos = grafoLido.vizinhosDoVertice(aresta.primeiroVertice);
            conferir(find(vizinhos.begin(), vizinhos.end(), aresta.segundoVertice) != vizinhos.end(),
                (caminho + ": aresta da solucao ausente").c_str());
        }
        conferir(contarFolhas(grafoLido.quantidadeDeVertices(), exemplo.solucao) == exemplo.folhas, caminho.c_str());
    }

    conferirFolhas(2, {{0, 1}}, 2, "Uma aresta deveria gerar 2 folhas");
    conferirFolhas(2, {{1, 0}}, 2, "Aresta invertida deveria gerar 2 folhas");
    conferirFolhas(1, {}, 0, "Vertice unico nao deveria ter folhas");
    conferirFolhas(4, {}, 0, "Lista vazia deveria gerar 0 folhas");
    conferirExcecao<out_of_range>([] { contarFolhas(3, {{3, 0}}); }, "Primeiro vertice invalido aceito");
    conferirExcecao<out_of_range>([] { contarFolhas(3, {{0, 3}}); }, "Segundo vertice invalido aceito");
    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{0, 0}}); }, "Laco aceito");
    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{0, 1}, {0, 1}}); }, "Duplicata aceita");
    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{0, 1}, {1, 0}}); }, "Duplicata invertida aceita");

    const Grafo grafo = lerGrafoMetis("tests/instancias/desempate.graph");
    const string esperada =
        "Folhas: 3\n"
        "Arestas:\n"
        "A B\nA C\nA D\nB E\nD F\n"
        "Vertices:\n"
        "A 1\nB 2\nC 3\nD 4\nE 5\nF 6\n";
    conferir(formatarSolucao(grafo, solucaoDoExemplo) == esperada, "Saida do exemplo desempate incorreta");

    const Grafo caminho = lerGrafoMetis("tests/instancias/caminho4.graph");
    conferir(formatarSolucao(caminho, {{0, 1}, {1, 2}, {2, 3}}) ==
        "Folhas: 2\nArestas:\nA B\nB C\nC D\nVertices:\nA 1\nB 2\nC 3\nD 4\n",
        "Saida do caminho incorreta");
    conferir(formatarSolucao(caminho, {{1, 0}}) ==
        "Folhas: 2\nArestas:\nB A\nVertices:\nA 1\nB 2\nC 3\nD 4\n",
        "Saida com aresta invertida incorreta");
    const Grafo estrela = lerGrafoMetis("tests/instancias/estrela5.graph");
    conferir(formatarSolucao(estrela, {{0, 1}, {0, 2}, {0, 3}, {0, 4}}) ==
        "Folhas: 4\nArestas:\nA B\nA C\nA D\nA E\nVertices:\nA 1\nB 2\nC 3\nD 4\nE 5\n",
        "Saida da estrela incorreta");
    const Grafo unico = lerGrafoMetis("tests/instancias/vertice_unico.graph");
    conferir(formatarSolucao(unico, {}) == "Folhas: 0\nArestas:\nVertices:\nA 1\n",
        "Saida do vertice unico incorreta");
    conferirExcecao<out_of_range>([&] { formatarSolucao(caminho, {{4, 0}}); }, "Indice invalido no formatador");
    conferirExcecao<invalid_argument>([&] { formatarSolucao(caminho, {{0, 3}}); }, "Aresta ausente aceita");
    conferirExcecao<invalid_argument>([&] { formatarSolucao(caminho, {{0, 0}}); }, "Laco aceito no formatador");
    conferirExcecao<invalid_argument>([&] { formatarSolucao(caminho, {{0, 1}, {1, 0}}); },
        "Duplicata aceita no formatador");

    Grafo grafoMaior(27);
    grafoMaior.adicionarAresta({0, 26});
    const string saidaMaior = formatarSolucao(grafoMaior, {{0, 26}});
    conferir(saidaMaior ==
        "Folhas: 2\nArestas:\nA AA\nVertices:\n"
        "A 1\nB 2\nC 3\nD 4\nE 5\nF 6\nG 7\nH 8\nI 9\nJ 10\nK 11\nL 12\nM 13\n"
        "N 14\nO 15\nP 16\nQ 17\nR 18\nS 19\nT 20\nU 21\nV 22\nW 23\nX 24\nY 25\nZ 26\nAA 27\n",
        "Saida com 27 vertices incorreta");

    cout << "teste_contagem: ok\n";
}
