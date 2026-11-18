/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Igor Aparecido Minucelli Pinto>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 18/11/2026
Objetivo    : Verificar se existem ciclos (loops) nas dependências entre documentos utilizando busca em profundidade (DFS) em um grafo direcionado.
Dificuldade : <<<A dificuldade foi representar o grafo de forma eficiente sem estourar o limite de tempo nos casos maiores e controlar os estados de visitação na DFS para identificar ciclos>>>
Uso de IA   : <<<Usei para estruturar a lista de adjacência estática em C e entender como usar a marcação de três estados na busca em profundidade para detectar loops>>>
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdbool.h>

#define MAXN 10005
#define MAXM 30005

int head[MAXN];
int to[MAXM];
int nxt[MAXM];
int edge_cnt;
int estado[MAXN];

void add_edge(int u, int v) {
    to[edge_cnt] = v;
    nxt[edge_cnt] = head[u];
    head[u] = edge_cnt++;
}

bool tem_ciclo(int u) {
    estado[u] = 1;

    for (int e = head[u]; e != -1; e = nxt[e]) {
        int v = to[e];
        if (estado[v] == 1) {
            return true;
        }
        if (estado[v] == 0) {
            if (tem_ciclo(v)) {
                return true;
            }
        }
    }

    estado[u] = 2;
    return false;
}

void resolver() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return;

    edge_cnt = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        estado[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        add_edge(a, b);
    }

    bool ciclo = false;
    for (int i = 1; i <= n; i++) {
        if (estado[i] == 0) {
            if (tem_ciclo(i)) {
                ciclo = true;
                break;
            }
        }
    }

    if (ciclo) {
        printf("SIM\n");
    } else {
        printf("NAO\n");
    }
}

int main() {
    int t;
    if (scanf("%d", &t) == 1) {
        while (t--) {
            resolver();
        }
    }
    return 0;
}
