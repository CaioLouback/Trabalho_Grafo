#include "algoritmos/arvore_parcial.hpp"
#include "grafo/leitor_metis.hpp"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

using namespace std;

void conferir(bool condicao, const char* mensagem) {
    if (!condicao) {
        cerr << mensagem << '\n';
        exit(EXIT_FAILURE);
    }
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

void conferirEstado(const Grafo& grafo, const ArvoreParcial& arvore, const vector<bool>& incluidos,
    const vector<size_t>& candidatos, const vector<Aresta>& arestas, bool completa) {
    for (size_t vertice = 0; vertice < incluidos.size(); ++vertice) {
        conferir(arvore.contem(vertice) == incluidos[vertice], "Inclusao incorreta");
        size_t externos = 0;
        for (size_t vizinho : grafo.vizinhosDoVertice(vertice)) {
            if (!incluidos[vizinho]) {
                ++externos;
            }
        }
        conferir(arvore.quantidadeDeVizinhosExternos(vertice) == externos, "Contador incorreto");
    }
    conferir(arvore.candidatos() == candidatos, "Candidatos incorretos");
    conferir(arvore.completa() == completa, "Conclusao incorreta");
    conferir(arvore.arestas().size() == arestas.size(), "Quantidade de arestas incorreta");
    for (size_t indice = 0; indice < arestas.size(); ++indice) {
        const auto& aresta = arvore.arestas()[indice];
        conferir(aresta.primeiroVertice == arestas[indice].primeiroVertice &&
            aresta.segundoVertice == arestas[indice].segundoVertice, "Aresta incorreta");
    }
}

int main() {
    const Grafo grafo = lerGrafoMetis("tests/instancias/desempate.graph");
    ArvoreParcial arvore(grafo, 0);
    conferirExcecao<out_of_range>([&] { ArvoreParcial(grafo, 6); }, "Raiz invalida aceita");
    conferirExcecao<out_of_range>([&] { arvore.expandir(6); }, "Indice invalido aceito");
    conferirExcecao<out_of_range>([&] { arvore.quantidadeDeVizinhosExternos(6); }, "Consulta invalida aceita");
    conferirExcecao<invalid_argument>([&] { arvore.expandir(1); }, "Vertice externo expandido");
    conferirEstado(grafo, arvore, {true, false, false, false, false, false}, {0}, {}, false);

    arvore.expandir(0);
    conferirExcecao<invalid_argument>([&] { arvore.expandir(0); }, "Expansao sem vizinhos externos aceita");
    conferirEstado(grafo, arvore, {true, true, true, true, false, false}, {1, 2, 3},
        {{0, 1}, {0, 2}, {0, 3}}, false);

    arvore.expandir(1);
    conferirEstado(grafo, arvore, {true, true, true, true, true, false}, {3, 4},
        {{0, 1}, {0, 2}, {0, 3}, {1, 4}}, false);

    arvore.expandir(3);
    conferirEstado(grafo, arvore, {true, true, true, true, true, true}, {},
        {{0, 1}, {0, 2}, {0, 3}, {1, 4}, {3, 5}}, true);

    const Grafo unico = lerGrafoMetis("tests/instancias/vertice_unico.graph");
    const ArvoreParcial arvoreUnitaria(unico, 0);
    conferirEstado(unico, arvoreUnitaria, {true}, {}, {}, true);

    const Grafo vazio(0);
    conferirExcecao<out_of_range>([&] { ArvoreParcial(vazio, 0); }, "Grafo vazio aceito");
    cout << "teste_arvore_parcial: ok\n";
}
