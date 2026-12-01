set -eu

executavel=$1
instancias=tests/instancias

conferir_saida() {
    esperada=$(cat)
    if ! obtida=$("$executavel" "$@") || [ "$obtida" != "$esperada" ]; then
        printf 'Saida inesperada para %s\n%s\n' "$*" "$obtida" >&2
        exit 1
    fi
}

conferir_erro() {
    trecho_esperado=$1
    shift
    codigo=0
    diagnostico=$("$executavel" "$@" 2>&1 >/dev/null) || codigo=$?
    case "$codigo:$diagnostico" in
        1:*"$trecho_esperado"*) return 0 ;;
    esac
    printf 'Erro inesperado para %s (codigo %s)\n%s\n' "$*" "$codigo" "$diagnostico" >&2
    exit 1
}

conferir_reproducao_por_semente_automatica() {
    modo=$1
    shift
    instancia=$1
    shift
    saida_automatica=$("$executavel" "$modo" "$@" "$instancia")
    primeira_linha=$(printf '%s\n' "$saida_automatica" | sed -n '1p')
    case "$primeira_linha" in
        'Semente: '[0-9]*)
            semente=${primeira_linha#'Semente: '}
            ;;
        *)
            printf 'Cabecalho de semente ausente para %s %s %s\n%s\n' "$modo" "$*" "$instancia" "$saida_automatica" >&2
            exit 1
            ;;
    esac
    saida_repetida=$("$executavel" "$modo" "$@" "$semente" "$instancia")
    if [ "$saida_automatica" != "$saida_repetida" ]; then
        printf 'Saida com semente automatica nao foi reproduzida para %s\n' "$modo" >&2
        exit 1
    fi
}

conferir_saida <<'FIM'
Arvore geradora com maximo de folhas
FIM

conferir_saida "$instancias/desempate.graph" <<'FIM'
Vertices: 6
Arestas: 7
FIM

conferir_saida --guloso "$instancias/desempate.graph" <<'FIM'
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
FIM

conferir_saida --guloso "$instancias/caminho4.graph" <<'FIM'
Folhas: 2
Arestas:
B A
B C
C D
Vertices:
A 1
B 2
C 3
D 4
FIM

conferir_saida --guloso "$instancias/estrela5.graph" <<'FIM'
Folhas: 4
Arestas:
A B
A C
A D
A E
Vertices:
A 1
B 2
C 3
D 4
E 5
FIM

conferir_saida --guloso "$instancias/vertice_unico.graph" <<'FIM'
Folhas: 0
Arestas:
Vertices:
A 1
FIM

conferir_saida --randomizado 0 5 42 "$instancias/desempate.graph" <<'FIM'
Semente: 42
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
FIM

conferir_saida --reativo 0 10 5 77 "$instancias/desempate.graph" <<'FIM'
Semente: 77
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
FIM

saida_rand_1=$("$executavel" --randomizado 0.5 30 2026 "$instancias/desempate.graph")
saida_rand_2=$("$executavel" --randomizado 0.5 30 2026 "$instancias/desempate.graph")
if [ "$saida_rand_1" != "$saida_rand_2" ]; then
    printf 'Randomizado nao reproduziu com a mesma semente\n' >&2
    exit 1
fi

saida_reat_1=$("$executavel" --reativo 0.1,0.3,0.5 300 30 2026 "$instancias/desempate.graph")
saida_reat_2=$("$executavel" --reativo 0.1,0.3,0.5 300 30 2026 "$instancias/desempate.graph")
if [ "$saida_reat_1" != "$saida_reat_2" ]; then
    printf 'Reativo nao reproduziu com a mesma semente\n' >&2
    exit 1
fi

conferir_reproducao_por_semente_automatica --randomizado "$instancias/desempate.graph" 0.3 30
conferir_reproducao_por_semente_automatica --reativo "$instancias/desempate.graph" 0.1,0.3,0.5 60 30

csv_temp=build/teste_cli_temp.csv
rm -f -- "$csv_temp"
"$executavel" --csv "$csv_temp" --guloso "$instancias/desempate.graph" >/dev/null
"$executavel" --csv "$csv_temp" --randomizado 0.3 30 42 "$instancias/desempate.graph" >/dev/null
"$executavel" --csv "$csv_temp" --reativo 0.1,0.3,0.5 300 30 42 "$instancias/desempate.graph" >/dev/null
total_linhas_csv=$(wc -l < "$csv_temp" | tr -d ' ')
cabecalho_obtido=$(sed -n '1p' "$csv_temp")
rm -f -- "$csv_temp"
if [ "$total_linhas_csv" != "4" ] || [ "$cabecalho_obtido" != "data_hora,instancia,vertices,arestas,algoritmo,alfa,iteracoes,bloco,semente,tempo_segundos,melhor_folhas,melhor_alfa,media_folhas" ]; then
    printf 'Arquivo CSV da CLI inesperado (linhas=%s)\n%s\n' "$total_linhas_csv" "$cabecalho_obtido" >&2
    exit 1
fi

conferir_erro '[--guloso] arquivo.graph' --csv
conferir_erro '[--guloso] arquivo.graph' --csv "$csv_temp" "$instancias/desempate.graph"
conferir_erro '[--guloso] arquivo.graph' --csv --guloso "$instancias/desempate.graph"

conferir_erro '[--guloso] arquivo.graph' --guloso
conferir_erro '[--guloso] arquivo.graph' --desconhecido
conferir_erro '[--guloso] arquivo.graph' --guloso --desconhecido
conferir_erro '[--guloso] arquivo.graph' --guloso "$instancias/desempate.graph" extra
conferir_erro '[--guloso] arquivo.graph' --randomizado 0.3 "$instancias/desempate.graph"
conferir_erro '[--guloso] arquivo.graph' --reativo 0.1,0.3 300 "$instancias/desempate.graph"
conferir_erro 'O parametro alfa deve estar entre 0 e 1' --randomizado 1.2 30 "$instancias/desempate.graph"
conferir_erro 'O parametro alfa deve estar entre 0 e 1' --randomizado -0.1 30 "$instancias/desempate.graph"
conferir_erro 'A quantidade de iteracoes deve ser pelo menos 1' --randomizado 0.3 0 "$instancias/desempate.graph"
conferir_erro 'Semente invalida' --randomizado 0.3 30 abc "$instancias/desempate.graph"
conferir_erro 'Lista de valores de alfa invalida' --reativo 0.1,,0.5 300 30 "$instancias/desempate.graph"
conferir_erro 'O tamanho do bloco deve ser pelo menos 1' --reativo 0.1,0.5 300 0 "$instancias/desempate.graph"
conferir_erro 'Nao foi possivel abrir o arquivo' --guloso "$instancias/arquivo_inexistente.graph"
conferir_erro 'Aresta sem reciprocidade' --guloso "$instancias/sem_reciprocidade.graph"
conferir_erro 'Grafo desconexo' "$instancias/desconexo.graph"
printf 'teste_cli: ok\n'
