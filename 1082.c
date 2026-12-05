/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 05/12/2026
Objetivo    : Encontrar e listar os componentes conexos de um grafo não direcionado utilizando busca em profundidade (DFS).
Dificuldade : Implementação de grafos, matriz de adjacência e ordenação dos vértices de cada componente.
Uso de IA   : Auxílio na estruturação do algoritmo de componentes conexos com DFS e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 30

int adj[MAX][MAX];
int visitado[MAX];
char componente[MAX];
int tam_comp;
int V, E;

/* Função de comparação para ordenar os vértices alfabeticamente */
int compara(const void *a, const void *b) {
    return (*(char*)a - *(char*)b);
}

/* Busca em Profundidade (DFS) para explorar o componente conexo */
void dfs(int u) {
    visitado[u] = 1;
    componente[tam_comp++] = u;
    
    for (int v = 0; v < V; v++) {
        if (adj[u][v] && !visitado[v]) {
            dfs(v);
        }
    }
}

int main() {
    int casos;
    if (scanf("%d", &casos) != 1) return 0;

    for (int c = 1; c <= casos; c++) {
        scanf("%d %d", &V, &E);

        /* Inicializa a matriz de adjacência e o vetor de visitados */
        memset(adj, 0, sizeof(adj));
        memset(visitado, 0, sizeof(visitado));

        for (int i = 0; i < E; i++) {
            char u, v;
            scanf(" %c %c", &u, &v);
            int u_idx = u - 'a';
            int v_idx = v - 'a';
            adj[u_idx][v_idx] = 1;
            adj[v_idx][u_idx] = 1;
        }

        printf("Case #%d:\n", c);
        int total_componentes = 0;

        for (int i = 0; i < V; i++) {
            if (!visitado[i]) {
                tam_comp = 0;
                dfs(i);

                /* Ordena os vértices do componente em ordem alfabética */
                qsort(componente, tam_comp, sizeof(char), compara);

                for (int j = 0; j < tam_comp; j++) {
                    printf("%c,", componente[j] + 'a');
                }
                printf("\n");
                total_componentes++;
            }
        }

        printf("%d connected components\n\n", total_componentes);
    }

    return 0;
}
