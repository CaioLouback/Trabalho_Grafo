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

template <typename Excecao, typename Funcao>
void conferirExcecao(Funcao funcao, const char* mensagem) {
    try {
        funcao();
    } catch (const Excecao&) {
        return;
    } catch (...) {
        conferir(false, mensagem);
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
        conferir(grafoLido.quantidadeDeVertices() == exemplo.adjacencias.size(),
            (caminho + ": Leitor retornou total de vertices incorreto").c_str());
        conferir(grafoLido.quantidadeDeArestas() == exemplo.arestas,
            (caminho + ": Leitor retornou total de arestas incorreto").c_str());
        for (size_t indice = 0; indice < exemplo.adjacencias.size(); ++indice) {
            vector<size_t> vizinhosLidos = grafoLido.vizinhosDoVertice(indice);
            sort(vizinhosLidos.begin(), vizinhosLidos.end());
            const string mensagem = caminho + ": Adjacencias lidas incorretas no vertice " + to_string(indice + 1);
            conferir(vizinhosLidos == exemplo.adjacencias[indice], mensagem.c_str());
        }
        conferir(contarFolhas(grafoLido.quantidadeDeVertices(), exemplo.solucao) == exemplo.folhas,
            (caminho + ": Contagem de folhas incorreta").c_str());
        const string prefixo = "Folhas: " + to_string(exemplo.folhas) + "\n";
        conferir(formatarSolucao(grafoLido, exemplo.solucao).rfind(prefixo, 0) == 0,
            (caminho + ": Saida formatada sem o total de folhas esperado").c_str());
    }

    conferirFolhas(2, {{0, 1}}, 2, "Uma aresta deveria gerar 2 folhas");
    conferirFolhas(1, {}, 0, "Vertice unico nao deveria ter folhas");
    conferirFolhas(5, {}, 0, "Arestas vazias nao deveriam gerar folhas");
    conferirFolhas(2, {{1, 0}}, 2, "Aresta em ordem invertida deveria gerar 2 folhas");
    conferirFolhas(3, {{2, 1}, {1, 0}}, 2, "Caminho em ordem invertida deveria gerar 2 folhas");
    conferirFolhas(4, {{1, 0}, {2, 0}, {3, 0}}, 3, "Estrela em ordem invertida deveria gerar 3 folhas");

    conferirExcecao<out_of_range>([] { contarFolhas(3, {{0, 3}}); },
        "Segundo vertice fora do intervalo deveria ser rejeitado");
    conferirExcecao<out_of_range>([] { contarFolhas(3, {{3, 0}}); },
        "Primeiro vertice fora do intervalo deveria ser rejeitado");
    conferirExcecao<out_of_range>([] { contarFolhas(3, {{5, 7}}); },
        "Ambos os vertices fora do intervalo deveriam ser rejeitados");
    conferirExcecao<out_of_range>([] { contarFolhas(3, {{0, 1}, {3, 2}}); },
        "Vertice fora do intervalo em aresta posterior deveria ser rejeitado");
    conferirExcecao<out_of_range>([] { contarFolhas(3, {{3, 3}}); },
        "Laco em vertice fora do intervalo deveria gerar out_of_range");

    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{1, 1}}); },
        "Laco deveria ser rejeitado");
    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{0, 1}, {2, 2}}); },
        "Laco em aresta posterior deveria ser rejeitado");
    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{0, 1}, {0, 1}}); },
        "Aresta repetida deveria ser rejeitada");
    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{0, 1}, {1, 0}}); },
        "Aresta repetida em ordem invertida deveria ser rejeitada");
    conferirExcecao<invalid_argument>([] { contarFolhas(3, {{0, 1}, {1, 2}, {1, 0}}); },
        "Aresta repetida nao consecutiva deveria ser rejeitada");

    Grafo grafo(6);
    const vector<Aresta> arestasDoGrafo{{0, 1}, {0, 2}, {0, 3}, {1, 4}, {2, 4}, {3, 5}, {4, 5}};
    for (Aresta aresta : arestasDoGrafo) {
        grafo.adicionarAresta(aresta);
    }
    const string verticesDoGrafo = "Vertices:\nA 1\nB 2\nC 3\nD 4\nE 5\nF 6\n";
    const string esperada =
        "Folhas: 3\n"
        "Arestas:\n"
        "A B\nA C\nA D\nB E\nD F\n" + verticesDoGrafo;
    conferir(formatarSolucao(grafo, solucaoDoExemplo) == esperada, "Saida do exemplo desempate incorreta");
    conferir(formatarSolucao(grafo, {{1, 0}, {0, 2}}) == "Folhas: 2\nArestas:\nB A\nA C\n" + verticesDoGrafo,
        "Saida com aresta em ordem invertida deveria manter a ordem recebida");
    conferir(formatarSolucao(grafo, {}) == "Folhas: 0\nArestas:\n" + verticesDoGrafo,
        "Saida com solucao vazia incorreta");

    const Grafo grafoUnico(1);
    conferir(formatarSolucao(grafoUnico, {}) == "Folhas: 0\nArestas:\nVertices:\nA 1\n",
        "Saida do vertice unico incorreta");

    conferirExcecao<invalid_argument>([&] { formatarSolucao(grafo, {{0, 4}}); },
        "Aresta inexistente no grafo deveria ser rejeitada");
    conferirExcecao<invalid_argument>([&] { formatarSolucao(grafo, {{4, 0}}); },
        "Aresta inexistente em ordem invertida deveria ser rejeitada");
    conferirExcecao<invalid_argument>([&] { formatarSolucao(grafo, {{0, 1}, {2, 3}}); },
        "Aresta inexistente depois de uma aresta valida deveria ser rejeitada");
    conferirExcecao<invalid_argument>([&] { formatarSolucao(grafo, {{0, 1}, {1, 0}}); },
        "Aresta repetida deveria ser rejeitada na formatacao");
    conferirExcecao<invalid_argument>([&] { formatarSolucao(grafo, {{2, 2}}); },
        "Laco deveria ser rejeitado na formatacao");
    conferirExcecao<out_of_range>([&] { formatarSolucao(grafo, {{0, 6}}); },
        "Vertice fora do intervalo deveria ser rejeitado na formatacao");
    conferirExcecao<out_of_range>([&] { formatarSolucao(grafo, {{6, 0}}); },
        "Primeiro vertice fora do intervalo deveria ser rejeitado na formatacao");

    Grafo grafoMaior(27);
    grafoMaior.adicionarAresta({0, 26});
    const string saidaMaior = formatarSolucao(grafoMaior, {{0, 26}});
    conferir(saidaMaior.find("Folhas: 2\nArestas:\nA AA\nVertices:\n") == 0, "Cabecalho da saida com rotulo AA incorreto");
    conferir(saidaMaior.size() >= 6 && saidaMaior.compare(saidaMaior.size() - 6, 6, "AA 27\n") == 0, "Ultima linha da saida incorreta");

    cout << "teste_contagem: ok\n";
}
