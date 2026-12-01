# Planejamento do Trabalho 2

## Tema do trabalho

O trabalho parte de um **grafo simples, não direcionado, conexo e sem pesos**. O objetivo é escolher arestas desse grafo que conectem todos os vértices sem formar ciclos e deixem o maior número possível de folhas. Uma folha é um vértice que tem exatamente uma aresta incidente na árvore resultante.

A **árvore geradora com máximo de folhas** foi a primeira preferência do grupo. Seguimos com o tema após a professora dar liberdade para o grupo manter sua escolha. O problema permite comparar como regras diferentes de expansão afetam a quantidade de folhas obtida. Em C++, vamos usar a mesma construção por expansão de vizinhos novos nas versões gulosa, gulosa randomizada e gulosa randomizada reativa.

## Andamento

As Fases 0, 1, 3, 4 e 5 estão concluídas. Gabriel conduziu a revisão da entrega do Caio na Fase 2 e implementou o guloso determinístico na Fase 3. Gianluca implementou e validou as versões randomizada, reativa e o verificador independente na Fase 4, executou o protocolo experimental final nas 30 instâncias MLSTP (1.500 execuções) e consolidou a planilha na Fase 5, liberando a Fase 6 (relatório no Overleaf com Caio).

| Fase | Responsável | Entregas | Como conferir antes de avançar | Estado     |
|---|---|---|---|------------|
| 0. Contratos iniciais | Gabriel | **0A** Definir numeração, formato das arestas e ferramentas de compilação. **0B** Preparar uma instância mínima com o resultado esperado da leitura. | As adjacências e a solução manual foram reproduzidas a partir do arquivo de exemplo. | Concluída  |
| 1. Grafo e leitura | Gabriel | **1A** Implementar o grafo e a consulta de vizinhos. **1B** Ler instâncias. **1C** Validar entradas. | Caio confere que o leitor produz as adjacências esperadas e rejeita uma entrada inválida antes de iniciar a Fase 2. | Concluída |
| 2. Contagem, saída e exemplos | Caio | **2A** Contar folhas pelas arestas da solução. **2B** Formatar a lista de arestas e o total de folhas. **2C** Preparar exemplos pequenos com os resultados esperados. | Gabriel confere a contagem e a saída dos exemplos antes de integrar o formatador. | Revisada por Gabriel |
| 3. Guloso e linha de comando | Gabriel | **3A** Manter a árvore parcial e a contagem de vizinhos disponíveis. **3B** Escolher a expansão e definir o desempate. **3C** Integrar à linha de comando e ao formatador. | Gianluca reproduz o passo a passo de uma instância à mão e identifica onde trocar a regra de escolha. | Concluída |
| 4. Randomização e verificador | Gianluca | **4A** Implementar a seleção com alfa fixo e semente. **4B** Implementar a seleção reativa por blocos. **4C** Verificar a estrutura da árvore e recalcular o objetivo com a função de Caio. **4D** Integrar os parâmetros à linha de comando e completar as instruções para Linux. | Gabriel roda as três versões, reproduz uma execução pela semente e confere casos válidos e inválidos. | Concluída |
| 5. Experimentos e tabelas | Gianluca, com apoio de Gabriel | **5A** Registrar execuções em CSV. **5B** Rodar o piloto e definir alfas, instâncias e valores de referência. **5C** Consolidar os resultados finais validados. **5D** Gerar as linhas em LaTeX e conferi-las com o CSV. | Caio recebe os dados validados e as linhas LaTeX para montar as tabelas. | Concluída |
| 6. Relatório e revisão | Caio, com revisão de Gabriel e Gianluca | **6A** Descrever o método, o verificador e o exemplo manual. **6B** Inserir tabelas e analisar os resultados. **6C** Revisar a conclusão, o exemplo para a prova e os itens exigidos no enunciado. | Os três conferem a conclusão com os dados e conseguem executar o exemplo à mão. | Planejada  |

## Como atualizar o progresso

O responsável pela fase executa e valida todas as suas subetapas. Ao iniciar a fase seguinte, o responsável por ela confere a entrega anterior. Quando as duas fases têm o mesmo responsável, ele próprio faz a conferência de passagem. Gabriel confere a Fase 0 e inicia a Fase 1. Caio confere a entrega da Fase 1 ao assumir a Fase 2. Gabriel confere a entrega da Fase 2 ao assumir a Fase 3.

Ao concluir uma subetapa, o responsável registra abaixo a entrega e onde encontrá-la, de preferência com o caminho do arquivo ou o hash do commit. Atualize o estado da fase na tabela para **em andamento**, **em revisão** ou **concluída** e registre a validação ou o ajuste que falta.

| Subetapa | Responsável | Entrega, validação ou pendência | Referência |
|---|---|---|---|
| 0A | Gabriel | Contrato inicial definido. Entrada METIS `.graph` sem pesos, saída por rótulos e build em C++17. | [Instruções de compilação](../INSTRUCOES.txt) |
| 0B | Gabriel | As adjacências conferem e as expansões por A, B e D produzem 5 arestas e 3 folhas. | [Instância de desempate](../tests/instancias/desempate.graph) |
| 1A | Gabriel | Grafo aprovado na revisão de Gabriel e validado em memória com o exemplo da 0B. `make` e `make test` passaram no Ubuntu via WSL após os ajustes de legibilidade. | [Interface do grafo](../src/grafo/grafo.hpp) |
| 1B | Gabriel | Leitor METIS implementado e conferido com a instância da 0B. A CLI exibiu 6 vértices e 7 arestas, e o teste verificou as seis adjacências. | [Instruções de execução](../INSTRUCOES.txt) |
| 1C | Gabriel | Revisão concluída. `make test` passou no WSL. A CLI aceitou o desempate e o vértice único e retornou código 1, com o diagnóstico esperado, em cada um dos cinco casos inválidos. | [Casos de teste](../tests/instancias/) |
| Conferência da Fase 1 | Caio | `teste_grafo` passou, com as adjacências do `desempate` e as cinco entradas inválidas. A CLI leu o `desempate` (6 vértices e 7 arestas) e as demais instâncias válidas e rejeitou as inválidas com a mensagem esperada. | [Casos de teste](../tests/instancias/) |
| 2A | Caio | `contarFolhas` conta os vértices de grau 1 pelas arestas da solução e lança `out_of_range` para vértice fora do intervalo. Testada com exemplos pequenos, inclusive vértice único (0 folhas). | [Contagem e saída](../src/contagem/contagem.hpp) |
| 2B | Caio | `formatarSolucao` imprime o total de folhas, as arestas na ordem recebida e o mapa rótulo-número, no formato do exemplo manual. O teste compara a saída completa do `desempate` e cobre rótulos de duas letras. | [Contagem e saída](../src/contagem/contagem.cpp) |
| 2C | Caio | Instâncias `caminho4`, `ciclo4`, `estrela5` e `k4`, com máximos de 2, 2, 4 e 3 folhas. O máximo do `desempate` é 3. Esses valores foram conferidos por força bruta. | [Exemplos](../tests/instancias/) e [teste](../tests/teste_contagem.cpp) |
| Revisão e passagem da Fase 2 | Gabriel | A contagem rejeita laços e duplicatas, inclusive invertidas, e o formatador rejeita arestas ausentes do grafo. A suíte confere adjacências, pertencimento das arestas, casos inválidos e a saída completa do caminho e da estrela. | [Teste de contagem](../tests/teste_contagem.cpp) |
| 3A | Gabriel | Árvore parcial implementada. O teste confere candidatos, contadores e arestas após as expansões por A, B e D. `make all test` passou no WSL. | [Teste da árvore parcial](../tests/teste_arvore_parcial.cpp) |
| 3B | Gabriel | Seleção gulosa implementada. O exemplo de desempate expande A, B e D e produz cinco arestas e três folhas. A suíte verifica a prioridade por vizinhos externos e o desempate lexicográfico. | [Teste do guloso](../tests/teste_guloso.cpp) |
| 3C | Gabriel | A opção `--guloso` imprime a solução e o comando de leitura continua disponível. O teste de integração confere a saída do desempate, do caminho, da estrela e do vértice único, além dos diagnósticos para entradas inválidas. | [Instruções](../INSTRUCOES.txt) e [teste da CLI](../tests/teste_cli.sh) |
| Conferência da Fase 3 | Gianluca | `make all test` (normal e com ASan/UBSan) passou no Linux. A execução do `desempate` reproduziu as expansões por A, B e D (5 arestas e 3 folhas), além de `caminho4`, `estrela5`, `ciclo4`, `k4` e `vertice_unico`. Ponto de troca da seleção confirmado em `escolherProximaExpansao` reaproveitando `ArvoreParcial`. | [Guloso](../src/algoritmos/guloso.cpp) e [árvore parcial](../src/algoritmos/arvore_parcial.hpp) |
| 4A | Gianluca | Guloso randomizado com alfa fixo, LRC por cardinalidade (`1 + floor(alfa * (k - 1))`) e semente em `mt19937_64` implementado reaproveitando `ArvoreParcial`. `make -j2 all test` e a execução com ASan/UBSan passaram no Linux, conferindo equivalência com o determinístico em `alfa = 0`, reprodução pela semente, superação do guloso em grafo armadilha (6 vs 5 folhas) e rejeição de parâmetros inválidos. | [Guloso randomizado](../src/algoritmos/guloso_randomizado.hpp) e [teste](../tests/teste_guloso_randomizado.cpp) |
| 4B | Gianluca | Guloso randomizado reativo por blocos implementado reutilizando `construirArvoreComAlfa`, com sorteio de alfa por `discrete_distribution` e atualização $q_i = (A_i / f^*)^{10}$ para maximização. `make -j2 all test` e ASan/UBSan passaram no Linux, confirmando reprodução por semente, convergência das probabilidades para o melhor alfa na armadilha (6 folhas), vértice único sem divisão por zero e rejeição de parâmetros inválidos. | [Guloso reativo](../src/algoritmos/guloso_reativo.hpp) e [teste](../tests/teste_guloso_reativo.cpp) |
| 4C | Gianluca | Verificador estrutural independente implementado em `src/contagem/verificador.hpp` e `.cpp`, validando intervalos, laços, duplicatas, pertencimento das arestas ao grafo, cardinalidade $n - 1$, conectividade por BFS e recálculo do objetivo via `contarFolhas`. `make -j2 all test` e ASan/UBSan passaram no Linux, aprovando todas as soluções das três heurísticas e rejeitando ciclos, desconexão, arestas ausentes e objetivos divergentes. | [Verificador](../src/contagem/verificador.hpp) e [teste](../tests/teste_verificador.cpp) |
| 4D | Gianluca | CLI integrada com `--randomizado` e `--reativo`, geração e impressão única da semente por data/hora (ou parâmetro opcional), validação de toda solução pelo verificador independente e atualização de `INSTRUCOES.txt` e `tests/teste_cli.sh`. `make -j2 all test` e ASan/UBSan na CLI passaram no Linux. | [CLI](../src/cli/main.cpp), [instruções](../INSTRUCOES.txt) e [teste da CLI](../tests/teste_cli.sh) |
| Conferência da Fase 4 | Gianluca | Executadas as três versões (`--guloso`, `--randomizado` e `--reativo`), confirmada a reprodução exata por semente (inclusive árvore alternativa iniciada em D com semente 7 no `desempate`) e validados os casos estruturais e de linha de comando válidos e inválidos (`make -j2 all test`). | [Teste do verificador](../tests/teste_verificador.cpp) e [teste da CLI](../tests/teste_cli.sh) |
| 5A | Gianluca | Registro de execuções em tabela única CSV implementado em `src/contagem/registro_csv.hpp` e `.cpp` e integrado à CLI via `--csv <arquivo.csv>`, medindo o tempo por `steady_clock` e exigindo aprovação pelo verificador antes da gravação. Teste de integração migrado para `tests/teste_cli.cpp` (sem scripts `.sh`). `make -j2 all test` (9 alvos) e ASan/UBSan passaram no Linux. | [Registro CSV](../src/contagem/registro_csv.hpp), [teste CSV](../tests/teste_registro_csv.cpp) e [teste da CLI](../tests/teste_cli.cpp) |
| 5B | Gianluca, com apoio de Gabriel | Selecionadas 7 instâncias estratificadas de `Existing_Instances` (MLSTP): `V0030_d10` (`Opt=15`), `V0050_d05` (`19`), `V0070_d20` (`63`), `V0100_d30` (`94`), `V0120_d50` (`116`), `V0150_d70` (`147`) e `V0200_d70` (`197`). Pelo piloto exploratório (`0.1–0.7`) e de confirmação via `make piloto` / `make resumir-piloto`, foram fechados os três alfas do randomizado (`0.05`, `0.15` e `0.30`, 30 iterações) e os cinco alfas do reativo (`0.05, 0.10, 0.15, 0.30, 0.50`, 300 iterações, bloco `30`). No piloto de confirmação (3 sementes), `0.05` atingiu `Opt` em `V0070_d20` e `V0100_d30`, `0.15`/`0.30` atingiram `Opt` em `V0050_d05` e o reativo atingiu 7/7 ótimos (~17,5 ms no máximo). | Referências `Opt` (`k=1`) das Tabelas 1 e 2 da seção 6.2 da [dissertação da UFC](https://repositorio.ufc.br/handle/riufc/40133); originais em [experimentos/instancias/originais](../experimentos/instancias/originais/), METIS em [experimentos/instancias/metis](../experimentos/instancias/metis/), alvos no [Makefile](../Makefile) e fonte em [MLSTP Benchmarks](https://data.mendeley.com/datasets/w98s4tvfn8/1). |
| 5C | Gianluca, com apoio de Gabriel | Protocolo experimental final ampliado para **30 instâncias** de `Existing_Instances` (cobrindo 30–200 vértices e densidades de 5% a 70%, preenchendo todas as 30 linhas da planilha modelo), executado via `make experimento` e consolidado via `make consolidar-experimento` (**1.500 execuções**: 10 execuções do guloso, 10 sementes de cada randomizado `0.05`/`0.15`/`0.30` com 30 iterações e 10 sementes do reativo `0.05,0.10,0.15,0.30,0.50` com 300 iterações e bloco 30, todas aprovadas pelo verificador). O reativo atingiu **22/30 ótimos `Opt`** (desvio médio `0,35%` no melhor e `0,77%` na média, tempo médio `0,016819 s`), superando o guloso (11/30, `1,74%`) e os randomizados fixos (14/30, 11/30 e 10/30). `make -j2 all test` e validação cruzada dos 150 grupos consolidados passaram. | [CSV bruto](../experimentos/resultados/execucoes_finais.csv), [CSV consolidado](../experimentos/resultados/consolidado_final.csv), [Makefile](../Makefile) e [instruções](../INSTRUCOES.txt). |
| 5D | Gianluca, com apoio de Gabriel | Referências `Opt` estruturadas para as 30 instâncias e criada cópia única da planilha em `experimentos/resultados/planilhas/TabelaDesvioPercentual_MaximoFolhas.xlsx` com todas as 30 linhas (linhas 6 a 35) preenchidas apenas na aba `ResultadosObtidos` (melhores resultados em `E:I`, `Opt` na coluna `Literatura` e `=MAX(D:I)` em `C`, mantendo `docs/TabelaDesvioPercentual_Trabalho2.xlsx` intacto e aproveitando a pré-estrutura da planilha original para o LaTeX). Fontes documentadas em `experimentos/resultados/planilhas/FONTES.md`: grafos de `Existing_Instances` do [MLSTP Benchmarks no Mendeley](https://data.mendeley.com/datasets/w98s4tvfn8/1) (Lucena, Maculan & Simonetti, 2010; Gendron et al., 2014) e valores ótimos `Opt` ($k=1$) das Tabelas 1 e 2 da seção 6.2 da [dissertação da UFC](https://repositorio.ufc.br/handle/riufc/40133) (Freitas Filho, 2019). Conferência de todas as 30 instâncias contra o CSV bruto e `make -j2 all test` passaram. Fase 5 encerrada e liberada para a Fase 6. | [Planilha consolidada](../experimentos/resultados/planilhas/TabelaDesvioPercentual_MaximoFolhas.xlsx), [Fontes](../experimentos/resultados/planilhas/FONTES.md), [Referências Opt](../experimentos/resultados/referencias_opt.csv) e [Makefile](../Makefile). |

## Exemplo manual da Fase 0

A primeira linha declara 6 vértices e 7 arestas. As linhas seguintes dão os vizinhos de cada vértice, na ordem de `1` a `6`, que correspondem a `A` até `F`. Cada aresta aparece nas listas dos dois extremos.

| Vértice | Vizinhos esperados |
|---|---|
| A | B, C, D |
| B | A, E |
| C | A, E |
| D | A, F |
| E | B, C, F |
| F | D, E |

### Como o guloso determinístico escolhe

O vértice inicial é o de maior grau no grafo. A partir dele, a cada rodada o algoritmo escolhe, entre os vértices que já estão na árvore, aquele com mais vizinhos ainda fora dela. A expansão liga o vértice escolhido a todos esses vizinhos. Nos dois critérios, um empate é resolvido pelo menor rótulo em ordem lexicográfica.

1. **Escolha inicial.** `A` e `E` empatam com grau 3. Escolhemos `A` e ligamos a ele `B`, `C` e `D`. A árvore agora contém quatro vértices.
2. **Primeira expansão após a inicial.** `B` e `C` podem incluir `E`, enquanto `D` pode incluir `F`. Cada candidato tem um vizinho novo. `B` vence o empate e adiciona a aresta `B–E`.
3. **Última expansão.** Recalculamos os candidatos. `C` ficou sem vizinhos novos porque `E` já entrou na árvore. `D` e `E` ainda podem incluir `F`. `D` vence o empate e adiciona `D–F`. O algoritmo termina porque todos os vértices estão na árvore.

Cada aresta nova liga a árvore a um vértice que ainda está fora dela, preservando a conectividade e evitando ciclos. Todo vértice recém-incluído entra como folha e pode se tornar interno se for expandido depois. Ao final, contamos os vértices de grau 1 na árvore. A escolha gulosa pode atingir o ótimo, como neste exemplo, mas pode produzir menos folhas que outra sequência de expansões em outros grafos.

```text
Folhas: 3
Arestas:
A B
A C
A D
B E
D F
Vertices:
A 1
B 2
C 3
D 4
E 5
F 6
```

As folhas são `C`, `E` e `F`. Quatro folhas exigiriam dois vértices internos adjacentes de grau 3, pois o grau máximo do grafo é 3. Os únicos candidatos são `A` e `E`, que não são adjacentes. Logo, três folhas é o ótimo deste exemplo.
