# Fontes dos dados da planilha consolidada

Este documento registra a origem exata das 30 instâncias e dos valores de referência preenchidos na aba `ResultadosObtidos` de `TabelaDesvioPercentual_MaximoFolhas.xlsx` (linhas 6 a 35).

## 1. Arquivos de grafo (instâncias MLSTP)

- **Repositório:** [Maximum Leaf Spanning Tree Problem Benchmarks — Mendeley Data (v1)](https://data.mendeley.com/datasets/w98s4tvfn8/1) (DOI: `10.17632/w98s4tvfn8.1`).
- **Pasta utilizada:** `Existing_Instances` (30 das 41 instâncias clássicas da literatura, cobrindo 30 a 200 vértices e densidades de 5% a 70%).
- **Origem na literatura:** instâncias clássicas originalmente introduzidas e avaliadas em:
  - Lucena, A., Maculan, N., & Simonetti, L. (2010). *Reformulations and solution algorithms for the maximum leaf spanning tree problem*. Computational Management Science.
  - Gendron, B., Lucena, A., da Cunha, A. S., & Simonetti, L. (2014). *Benders Decomposition, Branch-and-Cut, and Hybrid Algorithms for the Minimum Connected Dominating Set Problem*. INFORMS Journal on Computing.
- **Arquivos locais no repositório:** originais baixados em `experimentos/instancias/originais/` e convertidos para o formato METIS (`.graph`) em `experimentos/instancias/metis/`.

## 2. Valores de referência da literatura (`Opt`, coluna `D`)

- **Fonte:** Freitas Filho, F. S. (2019). *O problema da k-floresta com máximo número de folhas*. Dissertação de Mestrado, Universidade Federal do Ceará (UFC) — [Repositório Institucional da UFC](https://repositorio.ufc.br/handle/riufc/40133).
- **Localização exata:** coluna `Opt` para `k = 1` (árvore geradora única com máximo de folhas) nas **Tabelas 1 e 2 da seção 6.2** (p. 46–47).
- **Tabela estruturada local:** `experimentos/resultados/referencias_opt.csv`.

## 3. Resultados experimentais dos algoritmos (colunas `E:I`)

- **Protocolo:** 10 execuções por instância e algoritmo (sementes `1` a `10` para as versões randomizadas e reativa), todas aprovadas pelo verificador estrutural independente (`src/contagem/verificador.cpp`).
- **Parâmetros:** Randomizado com $\alpha \in \{0{,}05,\; 0{,}15,\; 0{,}30\}$ (30 iterações); Reativo com $\alpha \in \{0{,}05,\; 0{,}10,\; 0{,}15,\; 0{,}30,\; 0{,}50\}$ (300 iterações, bloco 30).
- **Dados de origem:** `experimentos/resultados/execucoes_finais.csv` (1.500 execuções brutas) e `experimentos/resultados/consolidado_final.csv` (150 grupos consolidados).
