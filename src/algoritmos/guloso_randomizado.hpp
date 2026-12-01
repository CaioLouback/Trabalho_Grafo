#ifndef GULOSO_RANDOMIZADO_HPP
#define GULOSO_RANDOMIZADO_HPP

#include "grafo/grafo.hpp"

#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

struct ResultadoRandomizado {
    std::vector<Aresta> arestas;
    double mediaDasFolhas;
};

std::vector<Aresta> construirArvoreComAlfa(const Grafo& grafo, double alfa, std::mt19937_64& gerador);

ResultadoRandomizado executarGulosoRandomizado(
    const Grafo& grafo, double alfa, std::size_t iteracoes, std::uint64_t semente);

std::vector<Aresta> construirArvoreGulosaRandomizada(
    const Grafo& grafo, double alfa, std::size_t iteracoes, std::uint64_t semente);

#endif
