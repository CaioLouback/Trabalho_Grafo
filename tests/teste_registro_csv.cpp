#include "contagem/registro_csv.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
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

void conferirArgumentoInvalido(const RegistroExecucaoCsv& registro, const char* mensagem) {
    try {
        formatarLinhaCsv(registro);
    } catch (const invalid_argument&) {
        return;
    }
    conferir(false, mensagem);
}

vector<string> lerLinhasDoArquivo(const string& caminho) {
    ifstream entrada(caminho);
    conferir(entrada.is_open(), "Nao foi possivel abrir o CSV gerado no teste");
    vector<string> linhas;
    string linha;
    while (getline(entrada, linha)) {
        linhas.push_back(linha);
    }
    return linhas;
}

int main() {
    conferir(cabecalhoCsv() ==
        "data_hora,instancia,vertices,arestas,algoritmo,alfa,iteracoes,bloco,semente,tempo_segundos,melhor_folhas,melhor_alfa,media_folhas",
        "Cabecalho CSV inesperado");

    const string dataHoraAtual = obterDataHoraIsoAtual();
    conferir(dataHoraAtual.size() == 19 && dataHoraAtual[4] == '-' && dataHoraAtual[7] == '-'
        && dataHoraAtual[10] == 'T' && dataHoraAtual[13] == ':' && dataHoraAtual[16] == ':',
        "Formato ISO de data/hora inesperado");

    RegistroExecucaoCsv guloso;
    guloso.dataHora = "2026-11-30T17:55:00";
    guloso.instancia = "tests/instancias/desempate.graph";
    guloso.vertices = 6;
    guloso.arestas = 7;
    guloso.algoritmo = "guloso";
    guloso.tempoSegundos = 0.000125;
    guloso.melhorFolhas = 3;

    conferir(formatarLinhaCsv(guloso) ==
        "2026-11-30T17:55:00,tests/instancias/desempate.graph,6,7,guloso,,,,,0.000125,3,,",
        "Linha CSV do guloso incorreta");

    RegistroExecucaoCsv randomizado = guloso;
    randomizado.algoritmo = "randomizado";
    randomizado.alfa = "0.3";
    randomizado.iteracoes = 30;
    randomizado.semente = 42;
    randomizado.temSemente = true;
    randomizado.tempoSegundos = 0.0015;
    randomizado.melhorFolhas = 3;
    randomizado.mediaDasFolhas = 2.8;
    randomizado.temMediaDasFolhas = true;

    conferir(formatarLinhaCsv(randomizado) ==
        "2026-11-30T17:55:00,tests/instancias/desempate.graph,6,7,randomizado,0.3,30,,42,0.001500,3,,2.8000",
        "Linha CSV do randomizado incorreta");

    RegistroExecucaoCsv reativo = randomizado;
    reativo.algoritmo = "reativo";
    reativo.alfa = "0.1;0.3;0.5";
    reativo.iteracoes = 300;
    reativo.tamanhoDoBloco = 30;
    reativo.semente = 2026;
    reativo.tempoSegundos = 0.012345;
    reativo.melhorFolhas = 3;
    reativo.melhorAlfa = 0.3;
    reativo.temMelhorAlfa = true;
    reativo.mediaDasFolhas = 2.95;

    conferir(formatarLinhaCsv(reativo) ==
        "2026-11-30T17:55:00,tests/instancias/desempate.graph,6,7,reativo,0.1;0.3;0.5,300,30,2026,0.012345,3,0.3,2.9500",
        "Linha CSV do reativo incorreta");

    const string caminhoTemporario = "build/teste_registro_temp.csv";
    remove(caminhoTemporario.c_str());
    registrarExecucaoCsv(caminhoTemporario, guloso);
    registrarExecucaoCsv(caminhoTemporario, randomizado);
    registrarExecucaoCsv(caminhoTemporario, reativo);

    const vector<string> linhas = lerLinhasDoArquivo(caminhoTemporario);
    remove(caminhoTemporario.c_str());
    conferir(linhas.size() == 4, "Arquivo CSV deveria ter cabecalho mais 3 linhas");
    conferir(linhas[0] == cabecalhoCsv(), "Primeira linha do CSV diferente do cabecalho");
    conferir(linhas[1] == formatarLinhaCsv(guloso), "Primeira execucao gravada incorretamente");
    conferir(linhas[2] == formatarLinhaCsv(randomizado), "Segunda execucao gravada incorretamente");
    conferir(linhas[3] == formatarLinhaCsv(reativo), "Terceira execucao gravada incorretamente");

    RegistroExecucaoCsv invalido = guloso;
    invalido.dataHora = "";
    conferirArgumentoInvalido(invalido, "Data/hora vazia aceita");
    invalido = guloso;
    invalido.instancia = "nome,com,virgula.graph";
    conferirArgumentoInvalido(invalido, "Instancia com virgula aceita");
    invalido = guloso;
    invalido.vertices = 0;
    conferirArgumentoInvalido(invalido, "Zero vertices aceito no CSV");
    invalido = guloso;
    invalido.algoritmo = "";
    conferirArgumentoInvalido(invalido, "Algoritmo vazio aceito no CSV");
    invalido = guloso;
    invalido.tempoSegundos = -0.1;
    conferirArgumentoInvalido(invalido, "Tempo negativo aceito no CSV");
    invalido = guloso;
    invalido.tempoSegundos = numeric_limits<double>::quiet_NaN();
    conferirArgumentoInvalido(invalido, "Tempo NaN aceito no CSV");
    invalido = reativo;
    invalido.melhorAlfa = 1.5;
    conferirArgumentoInvalido(invalido, "Melhor alfa fora do intervalo aceito");
    invalido = randomizado;
    invalido.mediaDasFolhas = -1.0;
    conferirArgumentoInvalido(invalido, "Media negativa aceita");

    bool falhouCaminhoVazio = false;
    try {
        registrarExecucaoCsv("", guloso);
    } catch (const invalid_argument&) {
        falhouCaminhoVazio = true;
    }
    conferir(falhouCaminhoVazio, "Caminho CSV vazio aceito");

    bool falhouDiretorioInexistente = false;
    try {
        registrarExecucaoCsv("build/pasta_inexistente_xyz/saida.csv", guloso);
    } catch (const runtime_error&) {
        falhouDiretorioInexistente = true;
    }
    conferir(falhouDiretorioInexistente, "Diretorio inexistente nao gerou runtime_error");

    cout << "teste_registro_csv: ok\n";
}
