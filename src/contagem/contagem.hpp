#ifndef CONTAGEM_HPP
#define CONTAGEM_HPP

#include "grafo/grafo.hpp"

#include <cstddef>
#include <string>
#include <vector>

std::size_t contarFolhas(std::size_t quantidadeDeVertices, const std::vector<Aresta>& arestas);

std::string formatarSolucao(const Grafo& grafo, const std::vector<Aresta>& arestas);

#endif
