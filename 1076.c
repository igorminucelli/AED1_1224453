/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 05/12/2026
Objetivo    : Calcular o número total de movimentos para percorrer todas as arestas de um grafo conexo (labirinto).
Dificuldade : Compreensão da propriedade de grafos em que cada aresta visitada é percorrida duas vezes (ida e volta).
Uso de IA   : Auxílio na estruturação do algoritmo de contagem de arestas e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;

    while (t--) {
        int n, v, a;
        scanf("%d", &n);
        scanf("%d %d", &v, &a);

        /* Matriz para marcar arestas já contabilizadas e evitar duplicatas */
        int adj[55][55];
        memset(adj, 0, sizeof(adj));

        int total_arestas = 0;

        for (int i = 0; i < a; i++) {
            int origem, destino;
            scanf("%d %d", &origem, &destino);

            // Como é um grafo não direcionado, se a aresta ainda não foi contada, contamos
            if (!adj[origem][destino] && !adj[destino][origem]) {
                adj[origem][destino] = 1;
                adj[destino][origem] = 1;
                total_arestas++;
            }
        }

        /* O carteiro/explorador percorre cada aresta de ida e volta (2 passos por aresta única) */
        int movimentos = total_arestas * 2;
        printf("%d\n", movimentos);
    }

    return 0;
}
