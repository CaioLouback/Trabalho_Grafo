#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

using namespace std;

namespace {
struct ResultadoComando {
    int codigo;
    string saida;
    string erro;
};

void conferir(bool condicao, const string& mensagem) {
    if (!condicao) {
        cerr << mensagem << '\n';
        exit(EXIT_FAILURE);
    }
}

string lerDescritor(int descritor) {
    string conteudo;
    char bloco[4096];
    ssize_t lidos = 0;
    while ((lidos = read(descritor, bloco, sizeof(bloco))) > 0) {
        conteudo.append(bloco, static_cast<size_t>(lidos));
    }
    close(descritor);
    return conteudo;
}

ResultadoComando executarComando(const string& executavel, const vector<string>& argumentos) {
    int tuboSaida[2];
    int tuboErro[2];
    conferir(pipe(tuboSaida) == 0 && pipe(tuboErro) == 0, "Falha ao criar tubos para o processo");

    const pid_t processo = fork();
    conferir(processo >= 0, "Falha ao criar processo filho");

    if (processo == 0) {
        dup2(tuboSaida[1], STDOUT_FILENO);
        dup2(tuboErro[1], STDERR_FILENO);
        close(tuboSaida[0]);
        close(tuboSaida[1]);
        close(tuboErro[0]);
        close(tuboErro[1]);

        vector<string> lista;
        lista.reserve(argumentos.size() + 1);
        lista.push_back(executavel);
        for (const string& argumento : argumentos) {
            lista.push_back(argumento);
        }
        vector<char*> argv;
        argv.reserve(lista.size() + 1);
        for (string& item : lista) {
            argv.push_back(&item[0]);
        }
        argv.push_back(nullptr);

        execv(executavel.c_str(), argv.data());
        _exit(127);
    }

    close(tuboSaida[1]);
    close(tuboErro[1]);

    ResultadoComando resultado;
    resultado.saida = lerDescritor(tuboSaida[0]);
    resultado.erro = lerDescritor(tuboErro[0]);

    int estado = 0;
    conferir(waitpid(processo, &estado, 0) == processo, "Falha ao aguardar processo filho");
    resultado.codigo = WIFEXITED(estado) ? WEXITSTATUS(estado) : -1;
    return resultado;
}

void conferirSaida(const string& executavel, const vector<string>& argumentos, const string& esperada) {
    const ResultadoComando resultado = executarComando(executavel, argumentos);
    conferir(resultado.codigo == 0 && resultado.saida == esperada,
        "Saida inesperada para o executavel (codigo " + to_string(resultado.codigo) + "):\n" + resultado.saida + resultado.erro);
}

void conferirErro(const string& executavel, const string& trechoEsperado, const vector<string>& argumentos) {
    const ResultadoComando resultado = executarComando(executavel, argumentos);
    conferir(resultado.codigo == 1 && resultado.erro.find(trechoEsperado) != string::npos,
        "Erro inesperado (codigo " + to_string(resultado.codigo) + "):\n" + resultado.erro);
}

void conferirReproducaoAutomatica(const string& executavel, const vector<string>& prefixo, const string& instancia) {
    vector<string> argsAutomaticos = prefixo;
    argsAutomaticos.push_back(instancia);
    const ResultadoComando automatico = executarComando(executavel, argsAutomaticos);
    conferir(automatico.codigo == 0, "Execucao com semente automatica falhou");

    const size_t quebra = automatico.saida.find('\n');
    conferir(quebra != string::npos, "Saida sem quebra de linha");
    const string primeiraLinha = automatico.saida.substr(0, quebra);
    const string prefixoSemente = "Semente: ";
    conferir(primeiraLinha.rfind(prefixoSemente, 0) == 0 && primeiraLinha.size() > prefixoSemente.size(),
        "Cabecalho de semente ausente: " + primeiraLinha);

    const string semente = primeiraLinha.substr(prefixoSemente.size());
    for (char caractere : semente) {
        conferir(isdigit(static_cast<unsigned char>(caractere)) != 0, "Semente nao numerica: " + semente);
    }

    vector<string> argsRepetidos = prefixo;
    argsRepetidos.push_back(semente);
    argsRepetidos.push_back(instancia);
    const ResultadoComando repetido = executarComando(executavel, argsRepetidos);
    conferir(repetido.codigo == 0 && repetido.saida == automatico.saida,
        "Saida com semente automatica nao foi reproduzida");
}
}

int main(int quantidadeDeArgumentos, char* argumentos[]) {
    conferir(quantidadeDeArgumentos == 2, "Uso: teste_cli <executavel>");
    const string executavel = argumentos[1];
    const string instancias = "tests/instancias";

    conferirSaida(executavel, {}, "Arvore geradora com maximo de folhas\n");
    conferirSaida(executavel, {instancias + "/desempate.graph"}, "Vertices: 6\nArestas: 7\n");

    const string saidaDesempate =
        "Folhas: 3\n"
        "Arestas:\n"
        "A B\nA C\nA D\nB E\nD F\n"
        "Vertices:\n"
        "A 1\nB 2\nC 3\nD 4\nE 5\nF 6\n";
    conferirSaida(executavel, {"--guloso", instancias + "/desempate.graph"}, saidaDesempate);
    conferirSaida(executavel, {"--guloso", instancias + "/caminho4.graph"},
        "Folhas: 2\nArestas:\nB A\nB C\nC D\nVertices:\nA 1\nB 2\nC 3\nD 4\n");
    conferirSaida(executavel, {"--guloso", instancias + "/estrela5.graph"},
        "Folhas: 4\nArestas:\nA B\nA C\nA D\nA E\nVertices:\nA 1\nB 2\nC 3\nD 4\nE 5\n");
    conferirSaida(executavel, {"--guloso", instancias + "/vertice_unico.graph"},
        "Folhas: 0\nArestas:\nVertices:\nA 1\n");

    conferirSaida(executavel, {"--randomizado", "0", "5", "42", instancias + "/desempate.graph"},
        "Semente: 42\n" + saidaDesempate);
    conferirSaida(executavel, {"--reativo", "0", "10", "5", "77", instancias + "/desempate.graph"},
        "Semente: 77\n" + saidaDesempate);

    const ResultadoComando rand1 = executarComando(
        executavel, {"--randomizado", "0.5", "30", "2026", instancias + "/desempate.graph"});
    const ResultadoComando rand2 = executarComando(
        executavel, {"--randomizado", "0.5", "30", "2026", instancias + "/desempate.graph"});
    conferir(rand1.codigo == 0 && rand2.codigo == 0 && rand1.saida == rand2.saida,
        "Randomizado nao reproduziu com a mesma semente");

    const ResultadoComando reat1 = executarComando(
        executavel, {"--reativo", "0.1,0.3,0.5", "300", "30", "2026", instancias + "/desempate.graph"});
    const ResultadoComando reat2 = executarComando(
        executavel, {"--reativo", "0.1,0.3,0.5", "300", "30", "2026", instancias + "/desempate.graph"});
    conferir(reat1.codigo == 0 && reat2.codigo == 0 && reat1.saida == reat2.saida,
        "Reativo nao reproduziu com a mesma semente");

    conferirReproducaoAutomatica(executavel, {"--randomizado", "0.3", "30"}, instancias + "/desempate.graph");
    conferirReproducaoAutomatica(executavel, {"--reativo", "0.1,0.3,0.5", "60", "30"}, instancias + "/desempate.graph");

    const string csvTemp = "build/teste_cli_temp.csv";
    remove(csvTemp.c_str());
    conferir(executarComando(executavel, {"--csv", csvTemp, "--guloso", instancias + "/desempate.graph"}).codigo == 0,
        "Falha ao registrar guloso em CSV pela CLI");
    conferir(executarComando(executavel, {"--csv", csvTemp, "--randomizado", "0.3", "30", "42", instancias + "/desempate.graph"}).codigo == 0,
        "Falha ao registrar randomizado em CSV pela CLI");
    conferir(executarComando(executavel, {"--csv", csvTemp, "--reativo", "0.1,0.3,0.5", "300", "30", "42", instancias + "/desempate.graph"}).codigo == 0,
        "Falha ao registrar reativo em CSV pela CLI");

    ifstream arquivoCsv(csvTemp);
    conferir(arquivoCsv.is_open(), "CSV gerado pela CLI nao pode ser aberto");
    vector<string> linhasCsv;
    string linha;
    while (getline(arquivoCsv, linha)) {
        linhasCsv.push_back(linha);
    }
    arquivoCsv.close();
    remove(csvTemp.c_str());
    conferir(linhasCsv.size() == 4 &&
        linhasCsv[0] == "data_hora,instancia,vertices,arestas,algoritmo,alfa,iteracoes,bloco,semente,tempo_segundos,melhor_folhas,melhor_alfa,media_folhas",
        "Arquivo CSV gerado pela CLI inesperado");

    conferirErro(executavel, "[--guloso] arquivo.graph", {"--csv"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--csv", csvTemp, instancias + "/desempate.graph"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--csv", "--guloso", instancias + "/desempate.graph"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--guloso"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--desconhecido"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--guloso", "--desconhecido"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--guloso", instancias + "/desempate.graph", "extra"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--randomizado", "0.3", instancias + "/desempate.graph"});
    conferirErro(executavel, "[--guloso] arquivo.graph", {"--reativo", "0.1,0.3", "300", instancias + "/desempate.graph"});
    conferirErro(executavel, "O parametro alfa deve estar entre 0 e 1", {"--randomizado", "1.2", "30", instancias + "/desempate.graph"});
    conferirErro(executavel, "O parametro alfa deve estar entre 0 e 1", {"--randomizado", "-0.1", "30", instancias + "/desempate.graph"});
    conferirErro(executavel, "A quantidade de iteracoes deve ser pelo menos 1", {"--randomizado", "0.3", "0", instancias + "/desempate.graph"});
    conferirErro(executavel, "Semente invalida", {"--randomizado", "0.3", "30", "abc", instancias + "/desempate.graph"});
    conferirErro(executavel, "Lista de valores de alfa invalida", {"--reativo", "0.1,,0.5", "300", "30", instancias + "/desempate.graph"});
    conferirErro(executavel, "O tamanho do bloco deve ser pelo menos 1", {"--reativo", "0.1,0.5", "300", "0", instancias + "/desempate.graph"});
    conferirErro(executavel, "Nao foi possivel abrir o arquivo", {"--guloso", instancias + "/arquivo_inexistente.graph"});
    conferirErro(executavel, "Aresta sem reciprocidade", {"--guloso", instancias + "/sem_reciprocidade.graph"});
    conferirErro(executavel, "Grafo desconexo", {instancias + "/desconexo.graph"});

    cout << "teste_cli: ok\n";
}
