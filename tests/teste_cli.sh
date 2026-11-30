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

conferir_erro '[--guloso] arquivo.graph' --guloso
conferir_erro '[--guloso] arquivo.graph' --desconhecido
conferir_erro '[--guloso] arquivo.graph' --guloso --desconhecido
conferir_erro '[--guloso] arquivo.graph' --guloso "$instancias/desempate.graph" extra
conferir_erro 'Nao foi possivel abrir o arquivo' --guloso "$instancias/arquivo_inexistente.graph"
conferir_erro 'Aresta sem reciprocidade' --guloso "$instancias/sem_reciprocidade.graph"
conferir_erro 'Grafo desconexo' "$instancias/desconexo.graph"
printf 'teste_cli: ok\n'
