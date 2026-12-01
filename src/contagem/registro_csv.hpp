#ifndef REGISTRO_CSV_HPP
#define REGISTRO_CSV_HPP

#include <cstddef>
#include <cstdint>
#include <string>

struct RegistroExecucaoCsv {
    std::string dataHora;
    std::string instancia;
    std::size_t vertices = 0;
    std::size_t arestas = 0;
    std::string algoritmo;
    std::string alfa;
    std::size_t iteracoes = 0;
    std::size_t tamanhoDoBloco = 0;
    std::uint64_t semente = 0;
    bool temSemente = false;
    double tempoSegundos = 0.0;
    std::size_t melhorFolhas = 0;
    double melhorAlfa = 0.0;
    bool temMelhorAlfa = false;
    double mediaDasFolhas = 0.0;
    bool temMediaDasFolhas = false;
};

std::string cabecalhoCsv();

std::string obterDataHoraIsoAtual();

std::string formatarLinhaCsv(const RegistroExecucaoCsv& registro);

void registrarExecucaoCsv(const std::string& caminhoCsv, const RegistroExecucaoCsv& registro);

#endif
