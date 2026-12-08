/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1148
Data        : 06/12/2026
Objetivo    : Encontrar a menor rota entre cidades em um grafo com arestas de custo zero quando há reciprocidade (acordo de paz).
Dificuldade : Grafos, Caminho Mínimo (Dijkstra) e verificação de arestas bidirecionais.
Uso de IA   : Auxílio na estruturação do algoritmo de Dijkstra.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000
#define MAXV 505

int grafo[MAXV][MAXV];
int dist[MAXV];
int visitado[MAXV];

void dijkstra(int origem, int destino, int n) {
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        visitado[i] = 0;
    }

    dist[origem] = 0;

    for (int i = 1; i <= n; i++) {
        int u = -1;
        int menor_dist = INF;

        // Encontra o vértice não visitado com a menor distância
        for (int j = 1; j <= n; j++) {
            if (!visitado[j] && dist[j] < menor_dist) {
                menor_dist = dist[j];
                u = j;
            }
        }

        if (u == -1 || dist[u] == INF) break;
        if (u == destino) break; // Otimização para parar ao atingir o destino

        visitado[u] = 1;

        for (int v = 1; v <= n; v++) {
            if (grafo[u][v] != INF) {
                int peso = grafo[u][v];
                // Se existe caminho de volta de v para u, o custo entre eles vira 0
                if (grafo[v][u] != INF) {
                    peso = 0;
                }

                if (dist[u] + peso < dist[v]) {
                    dist[v] = dist[u] + peso;
                }
            }
        }
    }
}

int main() {
    int n, e;
    while (scanf("%d %d", &n, &e) == 2 && (n != 0 || e != 0)) {
        // Inicializa a matriz de adjacência
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                grafo[i][j] = INF;
            }
        }

        for (int i = 0; i < e; i++) {
            int u, v, h;
            scanf("%d %d %d", &u, &v, &h);
            grafo[u][v] = h;
        }

        int k;
        scanf("%d", &k);

        for (int i = 0; i < k; i++) {
            int origem, destino;
            scanf("%d %d", &origem, &destino);

            dijkstra(origem, destino, n);

            if (dist[destino] == INF) {
                printf("Nao e possivel entregar a carta\n");
            } else {
                printf("%d\n", dist[destino]);
            }
        }
        printf("\n");
    }
    return 0;
}
