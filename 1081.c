/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1081
Data        : 05/12/2026
Objetivo    : Resolver o problema Beecrowd 1081 (DFSr - Hierarquia de Profundidade) simulando uma Busca em Profundidade (DFS) em grafos direcionados para gerar a árvore de caminhos com indentação e formatação correta.
Dificuldade : Grafos, busca em profundidade (DFS) e formatação rigorosa de saída.
Uso de IA   : Auxílio na estruturação da solução em C com o cabeçalho personalizado e correção da saída exigida pelo beecrowd.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

#define MAX 25

int adj[MAX][MAX];
int visitado[MAX];
int v, e;
int encontrou_caminho;

// Função recursiva para realizar a DFS e imprimir a árvore com indentação e o formato exato
void dfs(int u, int nivel) {
    visitado[u] = 1;

    for (int v_dest = 0; v_dest < v; v_dest++) {
        if (adj[u][v_dest]) {
            // Imprime a indentação correta (2 espaços por nível)
            for (int i = 0; i <= nivel; i++) {
                printf("  ");
            }
            
            // Imprime no formato exato exigido: u-v pathR(G,v) se for novo caminho, ou u-v senão
            if (!visitado[v_dest]) {
                printf("%d-%d pathR(G,%d)\n", u, v_dest, v_dest);
                encontrou_caminho = 1;
                dfs(v_dest, nivel + 1);
            } else {
                printf("%d-%d\n", u, v_dest);
            }
        }
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int caso = 1; caso <= n; caso++) {
        scanf("%d %d", &v, &e);

        memset(adj, 0, sizeof(adj));
        memset(visitado, 0, sizeof(visitado));

        for (int i = 0; i < e; i++) {
            int origem, destino;
            scanf("%d %d", &origem, &destino);
            adj[origem][destino] = 1;
        }

        printf("Caso %d:\n", caso);

        for (int i = 0; i < v; i++) {
            if (!visitado[i]) {
                encontrou_caminho = 0;
                dfs(i, 0);
                if (encontrou_caminho) {
                    printf("\n");
                }
            }
        }
    }

    return 0;
}
