#include "contagem/registro_csv.hpp"

#include <cmath>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace {
bool campoCsvSeguro(const string& texto) {
    if (texto.empty()) {
        return false;
    }
    for (char caractere : texto) {
        if (caractere == ',' || caractere == '\n' || caractere == '\r' || caractere == '"') {
            return false;
        }
    }
    return true;
}

void validarRegistroCsv(const RegistroExecucaoCsv& registro) {
    if (!campoCsvSeguro(registro.dataHora)) {
        throw invalid_argument("Data/hora invalida para registro CSV");
    }
    if (!campoCsvSeguro(registro.instancia)) {
        throw invalid_argument("Identificador de instancia invalido para registro CSV");
    }
    if (registro.vertices == 0) {
        throw invalid_argument("Quantidade de vertices invalida para registro CSV");
    }
    if (!campoCsvSeguro(registro.algoritmo)) {
        throw invalid_argument("Nome de algoritmo invalido para registro CSV");
    }
    if (!registro.alfa.empty() && !campoCsvSeguro(registro.alfa)) {
        throw invalid_argument("Campo alfa invalido para registro CSV");
    }
    if (!isfinite(registro.tempoSegundos) || registro.tempoSegundos < 0.0) {
        throw invalid_argument("Tempo de execucao invalido para registro CSV");
    }
    if (registro.temMelhorAlfa && (!isfinite(registro.melhorAlfa) || registro.melhorAlfa < 0.0 || registro.melhorAlfa > 1.0)) {
        throw invalid_argument("Melhor alfa invalido para registro CSV");
    }
    if (registro.temMediaDasFolhas && (!isfinite(registro.mediaDasFolhas) || registro.mediaDasFolhas < 0.0)) {
        throw invalid_argument("Media de folhas invalida para registro CSV");
    }
}

bool arquivoVazioOuInexistente(const string& caminhoCsv) {
    ifstream entrada(caminhoCsv, ios::binary | ios::ate);
    if (!entrada.is_open()) {
        return true;
    }
    return entrada.tellg() <= 0;
}
}

string cabecalhoCsv() {
    return "data_hora,instancia,vertices,arestas,algoritmo,alfa,iteracoes,bloco,semente,tempo_segundos,melhor_folhas,melhor_alfa,media_folhas";
}

string obterDataHoraIsoAtual() {
    const time_t agora = time(nullptr);
    const tm* calendario = localtime(&agora);
    if (calendario == nullptr) {
        return "1970-01-01T00:00:00";
    }
    char buffer[32];
    if (strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%S", calendario) == 0) {
        return "1970-01-01T00:00:00";
    }
    return string(buffer);
}

string formatarLinhaCsv(const RegistroExecucaoCsv& registro) {
    validarRegistroCsv(registro);

    ostringstream linha;
    linha.imbue(locale::classic());
    linha << registro.dataHora << ','
          << registro.instancia << ','
          << registro.vertices << ','
          << registro.arestas << ','
          << registro.algoritmo << ','
          << registro.alfa << ',';

    if (registro.iteracoes > 0) {
        linha << registro.iteracoes;
    }
    linha << ',';

    if (registro.tamanhoDoBloco > 0) {
        linha << registro.tamanhoDoBloco;
    }
    linha << ',';

    if (registro.temSemente) {
        linha << registro.semente;
    }
    linha << ',' << fixed << setprecision(6) << registro.tempoSegundos << ','
          << registro.melhorFolhas << ',';

    if (registro.temMelhorAlfa) {
        ostringstream fluxoAlfa;
        fluxoAlfa.imbue(locale::classic());
        fluxoAlfa << defaultfloat << setprecision(6) << registro.melhorAlfa;
        linha << fluxoAlfa.str();
    }
    linha << ',';

    if (registro.temMediaDasFolhas) {
        linha << fixed << setprecision(4) << registro.mediaDasFolhas;
    }

    return linha.str();
}

void registrarExecucaoCsv(const string& caminhoCsv, const RegistroExecucaoCsv& registro) {
    if (caminhoCsv.empty()) {
        throw invalid_argument("Caminho do arquivo CSV nao pode ser vazio");
    }
    const string linha = formatarLinhaCsv(registro);
    const bool precisaCabecalho = arquivoVazioOuInexistente(caminhoCsv);

    ofstream saida(caminhoCsv, ios::app);
    if (!saida.is_open()) {
        throw runtime_error("Nao foi possivel abrir o arquivo CSV para escrita");
    }
    if (precisaCabecalho) {
        saida << cabecalhoCsv() << '\n';
    }
    saida << linha << '\n';
    if (!saida.good()) {
        throw runtime_error("Falha ao gravar no arquivo CSV");
    }
}
