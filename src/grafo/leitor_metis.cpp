#include "leitor_metis.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_set>

using namespace std;

namespace {
bool lerLinhaDoGrafo(istream& arquivo, string& linha) {
    while (getline(arquivo, linha)) {
        const size_t inicio = linha.find_first_not_of(" \t\r");
        if (inicio == string::npos || linha[inicio] != '%') {
            return true;
        }
    }
    return false;
}

size_t lerNumero(const string& texto) {
    if (texto.empty() || texto.find_first_not_of("0123456789") != string::npos) {
        throw runtime_error("Numero invalido no arquivo METIS: " + texto);
    }

    istringstream entrada(texto);
    size_t numero = 0;
    if (!(entrada >> numero)) {
        throw runtime_error("Numero invalido no arquivo METIS: " + texto);
    }
    return numero;
}

void conferirConectividade(const Grafo& grafo) {
    vector<bool> visitados(grafo.quantidadeDeVertices(), false);
    vector<size_t> verticesAlcancados{0};
    visitados[0] = true;
    for (size_t posicao = 0; posicao < verticesAlcancados.size(); ++posicao) {
        for (size_t vizinho : grafo.vizinhosDoVertice(verticesAlcancados[posicao])) {
            if (!visitados[vizinho]) {
                visitados[vizinho] = true;
                verticesAlcancados.push_back(vizinho);
            }
        }
    }
    if (verticesAlcancados.size() != grafo.quantidadeDeVertices()) {
        throw runtime_error("Grafo desconexo: existem vertices fora do componente do vertice 1");
    }
}
}

Grafo lerGrafoMetis(const string& caminho) {
    ifstream arquivo(caminho);
    if (!arquivo) {
        throw runtime_error("Nao foi possivel abrir o arquivo: " + caminho);
    }

    string linha;
    if (!lerLinhaDoGrafo(arquivo, linha)) {
        throw runtime_error("Cabecalho METIS ausente");
    }
    istringstream cabecalho(linha);
    string vertices, arestas, formato, campoExtra;
    if (!(cabecalho >> vertices >> arestas)) {
        throw runtime_error("Cabecalho METIS incompleto");
    }
    if ((cabecalho >> formato) && (lerNumero(formato) != 0 || (cabecalho >> campoExtra))) {
        throw runtime_error("Apenas o formato METIS sem pesos e aceito");
    }

    const size_t quantidadeDeVertices = lerNumero(vertices);
    const size_t quantidadeDeArestas = lerNumero(arestas);
    if (quantidadeDeVertices == 0) {
        throw runtime_error("O grafo deve ter pelo menos um vertice");
    }

    vector<unordered_set<size_t>> vizinhosDeclarados;
    vector<Aresta> arestasLidas;
    for (size_t indice = 0; indice < quantidadeDeVertices; ++indice) {
        if (!lerLinhaDoGrafo(arquivo, linha)) {
            throw runtime_error("Lista de adjacencia ausente para o vertice " + to_string(indice + 1));
        }
        vizinhosDeclarados.emplace_back();
        auto& vizinhosDoVertice = vizinhosDeclarados.back();
        istringstream vizinhos(linha);
        string identificador;
        while (vizinhos >> identificador) {
            const size_t vizinho = lerNumero(identificador);
            if (vizinho == 0 || vizinho > quantidadeDeVertices || vizinho - 1 == indice) {
                throw runtime_error("Vizinho invalido para o vertice " + to_string(indice + 1));
            }
            const size_t indiceDoVizinho = vizinho - 1;
            const bool inserido = vizinhosDoVertice.insert(indiceDoVizinho).second;
            if (!inserido) {
                throw runtime_error("Vizinho " + to_string(vizinho) + " repetido na lista do vertice "
                    + to_string(indice + 1));
            }
            if (indice < indiceDoVizinho) {
                arestasLidas.push_back({indice, indiceDoVizinho});
            }
        }
    }

    if (lerLinhaDoGrafo(arquivo, linha)) {
        throw runtime_error("Linha excedente apos as listas de adjacencia");
    }
    if (arquivo.bad() || !arquivo.eof()) {
        throw runtime_error("Falha durante a leitura do arquivo: " + caminho);
    }

    for (size_t indice = 0; indice < vizinhosDeclarados.size(); ++indice) {
        for (size_t vizinho : vizinhosDeclarados[indice]) {
            if (vizinhosDeclarados[vizinho].count(indice) == 0) {
                throw runtime_error("Aresta sem reciprocidade: o vertice " + to_string(indice + 1)
                    + " lista " + to_string(vizinho + 1) + ", mas o inverso falta");
            }
        }
    }

    if (arestasLidas.size() != quantidadeDeArestas) {
        throw runtime_error("Quantidade de arestas diferente do cabecalho METIS");
    }

    Grafo grafo(quantidadeDeVertices);
    for (Aresta aresta : arestasLidas) {
        grafo.adicionarAresta(aresta);
    }
    conferirConectividade(grafo);
    return grafo;
}
