/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 05/12/2026
Objetivo    : Encontrar o menor custo de rota em um grafo utilizando o algoritmo de Dijkstra com restrições de caminho obrigatório.
Dificuldade : Adaptação do algoritmo de Dijkstra para lidar com cidades de reparo em linha reta e desvios permitidos.
Uso de IA   : Auxílio na estruturação do algoritmo de Dijkstra adaptado para o problema 1123 e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 260
#define INF 1e9

int grafo[MAX][MAX];
int dist[MAX];
int visitado[MAX];

int dijkstra(int inicio, int destino, int n) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visitado[i] = 0;
    }
    
    dist[inicio] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1;
        int menorDist = INF;

        // Encontra o vértice não visitado com a menor distância
        for (int j = 0; j < n; j++) {
            if (!visitado[j] && dist[j] < menorDist) {
                menorDist = dist[j];
                u = j;
            }
        }

        if (u == -1 || u == destino) break;
        visitado[u] = 1;

        for (int v = 0; v < n; v++) {
            if (grafo[u][v] != INF && !visitado[v]) {
                // Se estamos na rota de reparo (valores < destino/cidade de destino fixa),
                // só podemos seguir estritamente em direção à cidade C-1 (reparo linear obrigatório)
                if (u < destino && v == u + 1) {
                    if (dist[u] + grafo[u][v] < dist[v]) {
                        dist[v] = dist[u] + grafo[u][v];
                    }
                } 
                // Se já saímos da rota de reparo ou estamos fora dela, podemos ir para qualquer vizinho
                else if (u >= destino) {
                    if (dist[u] + grafo[u][v] < dist[v]) {
                        dist[v] = dist[u] + grafo[u][v];
                    }
                }
            }
        }
    }

    return dist[destino];
}

int main() {
    int n, m, c, k;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) && (n || m || c || k)) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                grafo[i][j] = INF;
            }
        }

        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            // Se a estrada faz parte do percurso obrigatório de reparos (entre 0 e C-1)
            if (u < c && v < c) {
                if (v == u + 1) grafo[u][v] = p;
                if (u == v + 1) grafo[v][u] = p;
            } else {
                // Estradas normais fora da rota obrigatória (ou conexões de saída)
                if (grafo[u][v] > p) {
                    grafo[u][v] = p;
                    grafo[v][u] = p;
                }
            }
        }

        // O destino final da rota de reparos é a cidade C - 1, partindo de K
        int resultado = dijkstra(k, c - 1, n);
        printf("%d\n", resultado);
    }

    return 0;
}
