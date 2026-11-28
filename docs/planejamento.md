# Planejamento do Trabalho 2

O projeto resolve o problema da árvore geradora com máximo de folhas em C++. A mesma construção por expansão de vizinhos novos será usada nas versões gulosa, gulosa randomizada e gulosa randomizada reativa.

## Andamento

O tema, a estratégia de implementação e a divisão de tarefas já foram definidos. A primeira entrega é a fase 0. As sete fases abaixo estão planejadas.

| Fase | Responsável | Entregas | Como conferir antes de avançar | Estado |
|---|---|---|---|---|
| 0. Contratos iniciais | Gabriel | **0A** Definir numeração, formato das arestas e ferramentas de compilação. **0B** Preparar uma instância mínima com o resultado esperado da leitura. | Caio e Gianluca conseguem montar uma solução manual no formato combinado. | Planejada |
| 1. Grafo e leitura | Gabriel | **1A** Implementar o grafo e a consulta de vizinhos. **1B** Ler instâncias. **1C** Validar entradas. | A instância mínima produz as adjacências esperadas e uma entrada inválida é rejeitada. | Planejada |
| 2. Contagem, saída e exemplos | Caio | **2A** Contar folhas pelas arestas da solução. **2B** Formatar a lista de arestas e o total de folhas. **2C** Preparar exemplos pequenos com os resultados esperados. | Gabriel confere a contagem e a saída dos exemplos antes de integrar o formatador. | Planejada |
| 3. Guloso e linha de comando | Gabriel | **3A** Manter a árvore parcial e a contagem de vizinhos disponíveis. **3B** Escolher a expansão e definir o desempate. **3C** Integrar à linha de comando e ao formatador. | Gianluca reproduz o passo a passo de uma instância à mão e identifica onde trocar a regra de escolha. | Planejada |
| 4. Randomização e verificador | Gianluca | **4A** Implementar a seleção com alfa fixo e semente. **4B** Implementar a seleção reativa por blocos. **4C** Verificar a estrutura da árvore e recalcular o objetivo com a função de Caio. **4D** Integrar os parâmetros à linha de comando e completar as instruções para Linux. | Gabriel roda as três versões, reproduz uma execução pela semente e confere casos válidos e inválidos. | Planejada |
| 5. Experimentos e tabelas | Gianluca, com apoio de Gabriel | **5A** Registrar execuções em CSV. **5B** Rodar o piloto e definir alfas, instâncias e valores de referência. **5C** Consolidar os resultados finais validados. **5D** Gerar as linhas em LaTeX e conferi-las com o CSV. | Caio recebe os dados validados e as linhas LaTeX para montar as tabelas. | Planejada |
| 6. Relatório e revisão | Caio, com revisão de Gabriel e Gianluca | **6A** Descrever o método, o verificador e o exemplo manual. **6B** Inserir tabelas e analisar os resultados. **6C** Revisar a conclusão, o exemplo para a prova e os itens exigidos no enunciado. | Os três conferem a conclusão com os dados e conseguem executar o exemplo à mão. | Planejada |

## Como atualizar o progresso

Ao concluir uma subetapa, o responsável registra abaixo a entrega e onde encontrá-la, de preferência com o caminho do arquivo ou o hash do commit. Atualize o estado da fase na tabela para **em andamento**, **em revisão** ou **concluída**. Quem recebe a próxima fase confere o critério de passagem e registra a validação ou o ajuste que falta.

| Subetapa | Responsável | Entrega, validação ou pendência | Referência |
|---|---|---|---|
| 0A | Gabriel | Contrato inicial definido. Entrada METIS `.graph` sem pesos, saída por rótulos e build em C++17. | [Instruções de compilação](../INSTRUCOES.txt) |
