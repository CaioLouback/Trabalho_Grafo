#ifndef GULOSO_REATIVO_HPP
#define GULOSO_REATIVO_HPP

#include "grafo/grafo.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

struct ResultadoReativo {
    std::vector<Aresta> arestas;
    double melhorAlfa;
    std::vector<double> probabilidadesFinais;
    double mediaDasFolhas;
};

ResultadoReativo executarGulosoReativo(
    const Grafo& grafo,
    const std::vector<double>& alfas,
    std::size_t iteracoes,
    std::size_t tamanhoDoBloco,
    std::uint64_t semente);

std::vector<Aresta> construirArvoreGulosaReativa(
    const Grafo& grafo,
    const std::vector<double>& alfas,
    std::size_t iteracoes,
    std::size_t tamanhoDoBloco,
    std::uint64_t semente);

#endif
