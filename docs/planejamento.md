# Planejamento do Trabalho 2

## Tema do trabalho

O trabalho parte de um **grafo simples, não direcionado, conexo e sem pesos**. O objetivo é escolher arestas desse grafo que conectem todos os vértices sem formar ciclos e deixem o maior número possível de folhas. Uma folha é um vértice que tem exatamente uma aresta incidente na árvore resultante.

A **árvore geradora com máximo de folhas** foi a primeira preferência do grupo. Seguimos com o tema após a professora dar liberdade para o grupo manter sua escolha. O problema permite comparar como regras diferentes de expansão afetam a quantidade de folhas obtida. Em C++, vamos usar a mesma construção por expansão de vizinhos novos nas versões gulosa, gulosa randomizada e gulosa randomizada reativa.

## Andamento

O tema, a estratégia de implementação e a divisão de tarefas já foram definidos. A Fase 0 está concluída, a Fase 1 aguarda o fechamento da revisão e a Fase 2 está em revisão.

| Fase | Responsável | Entregas | Como conferir antes de avançar | Estado     |
|---|---|---|---|------------|
| 0. Contratos iniciais | Gabriel | **0A** Definir numeração, formato das arestas e ferramentas de compilação. **0B** Preparar uma instância mínima com o resultado esperado da leitura. | As adjacências e a solução manual foram reproduzidas a partir do arquivo de exemplo. | Concluída  |
| 1. Grafo e leitura | Gabriel | **1A** Implementar o grafo e a consulta de vizinhos. **1B** Ler instâncias. **1C** Validar entradas. | Caio confere que o leitor produz as adjacências esperadas e rejeita uma entrada inválida antes de iniciar a Fase 2. | Concluída  |
| 2. Contagem, saída e exemplos | Caio | **2A** Contar folhas pelas arestas da solução. **2B** Formatar a lista de arestas e o total de folhas. **2C** Preparar exemplos pequenos com os resultados esperados. | Gabriel confere a contagem e a saída dos exemplos antes de integrar o formatador. | Em revisão |
| 3. Guloso e linha de comando | Gabriel | **3A** Manter a árvore parcial e a contagem de vizinhos disponíveis. **3B** Escolher a expansão e definir o desempate. **3C** Integrar à linha de comando e ao formatador. | Gianluca reproduz o passo a passo de uma instância à mão e identifica onde trocar a regra de escolha. | Planejada  |
| 4. Randomização e verificador | Gianluca | **4A** Implementar a seleção com alfa fixo e semente. **4B** Implementar a seleção reativa por blocos. **4C** Verificar a estrutura da árvore e recalcular o objetivo com a função de Caio. **4D** Integrar os parâmetros à linha de comando e completar as instruções para Linux. | Gabriel roda as três versões, reproduz uma execução pela semente e confere casos válidos e inválidos. | Planejada  |
| 5. Experimentos e tabelas | Gianluca, com apoio de Gabriel | **5A** Registrar execuções em CSV. **5B** Rodar o piloto e definir alfas, instâncias e valores de referência. **5C** Consolidar os resultados finais validados. **5D** Gerar as linhas em LaTeX e conferi-las com o CSV. | Caio recebe os dados validados e as linhas LaTeX para montar as tabelas. | Planejada  |
| 6. Relatório e revisão | Caio, com revisão de Gabriel e Gianluca | **6A** Descrever o método, o verificador e o exemplo manual. **6B** Inserir tabelas e analisar os resultados. **6C** Revisar a conclusão, o exemplo para a prova e os itens exigidos no enunciado. | Os três conferem a conclusão com os dados e conseguem executar o exemplo à mão. | Planejada  |

## Como atualizar o progresso

O responsável pela fase executa e valida todas as suas subetapas. Ao iniciar a fase seguinte, o responsável por ela confere a entrega anterior. Quando as duas fases têm o mesmo responsável, ele próprio faz a conferência de passagem. Gabriel confere a Fase 0 e inicia a Fase 1. Caio confere a entrega da Fase 1 ao assumir a Fase 2. Gabriel confere a entrega da Fase 2 ao assumir a Fase 3.

Ao concluir uma subetapa, o responsável registra abaixo a entrega e onde encontrá-la, de preferência com o caminho do arquivo ou o hash do commit. Atualize o estado da fase na tabela para **em andamento**, **em revisão** ou **concluída** e registre a validação ou o ajuste que falta.

| Subetapa | Responsável | Entrega, validação ou pendência                                                                                                                                                                                                                                                                                                                                                                                                     | Referência |
|---|---|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---|
| 0A | Gabriel | Contrato inicial definido. Entrada METIS `.graph` sem pesos, saída por rótulos e build em C++17.                                                                                                                                                                                                                                                                                                                                    | [Instruções de compilação](../INSTRUCOES.txt) |
| 0B | Gabriel | Conferência técnica executada pelo Codex a pedido de Gabriel. As adjacências conferem e as expansões por A, B e D produzem 5 arestas e 3 folhas.                                                                                                                                                                                                                                                                                    | [Instância de desempate](../tests/instancias/desempate.graph) |
| 1A | Gabriel | Grafo aprovado na revisão de Gabriel e validado em memória com o exemplo da 0B. `make` e `make test` passaram no Ubuntu via WSL após os ajustes de legibilidade.                                                                                                                                                                                                                                                                    | [Interface do grafo](../src/grafo/grafo.hpp) |
| 1B | Gabriel | Leitor METIS implementado e conferido com a instância da 0B. A CLI exibiu 6 vértices e 7 arestas, e o teste verificou as seis adjacências.                                                                                                                                                                                                                                                                                          | [Instruções de execução](../INSTRUCOES.txt) |
| 1C | Gabriel | Validação estrutural implementada. `make test` passou no Ubuntu via WSL com dois arquivos válidos e cinco inválidos. Aguardando revisão de Gabriel.                                                                                                                                                                                                                                                                                 | [Casos de teste](../tests/instancias/) |
| Conferência da Fase 1 | Caio | `teste_grafo` passou, com as adjacências do `desempate` e as cinco entradas inválidas. A CLI leu o `desempate` (6 vértices e 7 arestas) e as demais instâncias válidas e rejeitou as inválidas com a mensagem esperada.                                                                                                                                                                                                             | [Casos de teste](../tests/instancias/) |
| 2A | Caio | `contarFolhas` conta os vértices de grau 1 pelas arestas da solução. Lança `out_of_range` para vértice fora do intervalo, no primeiro ou no segundo extremo, e `invalid_argument` para laço e para aresta repetida, inclusive em ordem invertida. O intervalo é checado antes do laço. Testada com exemplos pequenos, vértice único (0 folhas), lista de arestas vazia, arestas em ordem invertida e todas as exceções.             | [Contagem e saída](../src/contagem/contagem.hpp) |
| 2B | Caio | `formatarSolucao` imprime o total de folhas, as arestas na ordem recebida e o mapa rótulo-número, no formato do exemplo manual. Além das rejeições de `contarFolhas`, lança `invalid_argument` para aresta que não existe no grafo, em qualquer ordem dos extremos. O teste compara a saída completa do `desempate` e cobre solução vazia, vértice único, aresta em ordem invertida, arestas inexistentes e rótulos de duas letras. | [Contagem e saída](../src/contagem/contagem.cpp) |
| 2C | Caio | Instâncias `caminho4`, `ciclo4`, `estrela5` e `k4`, além do `desempate`, com o máximo de folhas anotado em comentário `%` (2, 2, 4 e 3 nas novas, 3 no `desempate`). `teste_contagem` lê cada instância, confere o total de vértices, o total de arestas e as adjacências de cada vértice, e depois confere a contagem de uma árvore ótima escrita à mão e o início da saída formatada.                                             | [Exemplos](../tests/instancias/) e [teste](../tests/teste_contagem.cpp) |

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
