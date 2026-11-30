#ifndef VERIFICADOR_HPP
#define VERIFICADOR_HPP

#include "grafo/grafo.hpp"

#include <cstddef>
#include <vector>

void validarArvoreGeradora(const Grafo& grafo, const std::vector<Aresta>& arestas);

std::size_t verificarSolucao(const Grafo& grafo, const std::vector<Aresta>& arestas);

std::size_t verificarSolucao(
    const Grafo& grafo,
    const std::vector<Aresta>& arestas,
    std::size_t folhasReportadas);

bool solucaoValida(
    const Grafo& grafo,
    const std::vector<Aresta>& arestas,
    std::size_t folhasReportadas);

#endif
