#ifndef ARVORE_PARCIAL_HPP
#define ARVORE_PARCIAL_HPP

#include "grafo/grafo.hpp"

#include <cstddef>
#include <vector>

class ArvoreParcial {
public:
    ArvoreParcial(const Grafo& grafo, std::size_t verticeInicial);
    ArvoreParcial(const Grafo&& grafo, std::size_t verticeInicial) = delete;

    void expandir(std::size_t vertice);
    bool contem(std::size_t vertice) const;
    std::size_t quantidadeDeVizinhosExternos(std::size_t vertice) const;
    std::vector<std::size_t> candidatos() const;
    const std::vector<Aresta>& arestas() const;
    bool completa() const;

private:
    void incluir(std::size_t vertice);

    const Grafo& grafo;
    std::vector<bool> incluidos;
    std::vector<std::size_t> vizinhosExternos;
    std::vector<Aresta> arestasDaArvore;
    std::size_t quantidadeDeIncluidos = 0;
};

#endif
