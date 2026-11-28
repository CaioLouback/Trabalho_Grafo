#ifndef GRAFO_HPP
#define GRAFO_HPP

#include <cstddef>
#include <string>
#include <vector>

struct Vertice {
    std::size_t indice;
    std::string rotulo;
};

struct Aresta {
    std::size_t primeiroVertice;
    std::size_t segundoVertice;
};

class Grafo {
public:
    explicit Grafo(std::size_t quantidadeDeVertices);

    void adicionarAresta(Aresta aresta);
    std::size_t quantidadeDeVertices() const;
    std::size_t quantidadeDeArestas() const;
    const Vertice& vertice(std::size_t indice) const;
    const std::vector<std::size_t>& vizinhosDoVertice(std::size_t indice) const;
    std::size_t grauDoVertice(std::size_t indice) const;

private:
    std::vector<Vertice> vertices;
    std::vector<std::vector<std::size_t>> adjacencias;
    std::size_t totalDeArestas = 0;
};

#endif
