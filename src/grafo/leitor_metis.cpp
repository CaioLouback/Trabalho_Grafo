#include "leitor_metis.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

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

    vector<Aresta> arestasLidas;
    for (size_t indice = 0; indice < quantidadeDeVertices; ++indice) {
        if (!lerLinhaDoGrafo(arquivo, linha)) {
            throw runtime_error("Lista de adjacencia ausente para o vertice " + to_string(indice + 1));
        }
        istringstream vizinhos(linha);
        string identificador;
        while (vizinhos >> identificador) {
            const size_t vizinho = lerNumero(identificador);
            if (vizinho == 0 || vizinho > quantidadeDeVertices || vizinho - 1 == indice) {
                throw runtime_error("Vizinho invalido para o vertice " + to_string(indice + 1));
            }
            if (indice < vizinho - 1) {
                arestasLidas.push_back({indice, vizinho - 1});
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
    return grafo;
}
