/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1085
Data        : 06/12/2026
Objetivo    : Encontrar a menor sequência de palavras conectando um idioma de origem a um de destino, sem repetir letras iniciais consecutivas.
Dificuldade : Grafos, Caminho Mínimo (Dijkstra modificado com estado de última letra).
Uso de IA   : Auxílio na estruturação do algoritmo de Dijkstra modificado para o problema 1085.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define INF 1000000000
#define MAXV 4010
#define MAXE 4010
#define MAX_HEAP 200000

// Lista de adjacência estática (Forward Star)
int head[MAXV];
int to[MAXE], weight[MAXE], letter[MAXE], next_edge[MAXE];
int edge_count = 0;

void add_edge(int u, int v, int w, int l) {
    to[edge_count] = v;
    weight[edge_count] = w;
    letter[edge_count] = l;
    next_edge[edge_count] = head[u];
    head[u] = edge_count++;
}

// Tamanho 55 para comportar palavras de até 50 chars + '\0' com folga
char langs[MAXV][55];
int num_langs = 0;

int get_id(const char* name) {
    for (int i = 0; i < num_langs; i++) {
        if (strcmp(langs[i], name) == 0) return i;
    }
    strcpy(langs[num_langs], name);
    return num_langs++;
}

// Fila de Prioridade (Min-Heap)
typedef struct {
    int dist;
    int u;
    int ult_letra;
} State;

State heap[MAX_HEAP];
int heap_size = 0;

void swap(State* a, State* b) {
    State temp = *a;
    *a = *b;
    *b = temp;
}

void push(int dist, int u, int ult_letra) {
    int i = heap_size++;
    heap[i].dist = dist;
    heap[i].u = u;
    heap[i].ult_letra = ult_letra;

    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p].dist > heap[i].dist) {
            swap(&heap[p], &heap[i]);
            i = p;
        } else {
            break;
        }
    }
}

State pop() {
    State min_val = heap[0];
    heap[0] = heap[--heap_size];
    int i = 0;
    while (2 * i + 1 < heap_size) {
        int left = 2 * i + 1, right = 2 * i + 2, smallest = i;
        if (heap[left].dist < heap[smallest].dist) smallest = left;
        if (right < heap_size && heap[right].dist < heap[smallest].dist) smallest = right;
        if (smallest != i) {
            swap(&heap[i], &heap[smallest]);
            i = smallest;
        } else {
            break;
        }
    }
    return min_val;
}

int dist[MAXV][27];

int main() {
    int m;
    while (scanf("%d", &m) == 1 && m != 0) {
        char origem_str[55], destino_str[55];
        scanf("%s %s", origem_str, destino_str);

        num_langs = 0;
        edge_count = 0;
        for (int i = 0; i < MAXV; i++) head[i] = -1;

        int id_origem = get_id(origem_str);
        int id_destino = get_id(destino_str);

        for (int i = 0; i < m; i++) {
            char u_str[55], v_str[55], palavra[55];
            scanf("%s %s %s", u_str, v_str, palavra);
            int u = get_id(u_str);
            int v = get_id(v_str);
            int w = (int)strlen(palavra);
            int l = palavra[0] - 'a';

            add_edge(u, v, w, l);
            add_edge(v, u, w, l);
        }

        for (int i = 0; i < num_langs; i++) {
            for (int j = 0; j < 27; j++) {
                dist[i][j] = INF;
            }
        }

        heap_size = 0;
        dist[id_origem][26] = 0;
        push(0, id_origem, 26);

        int resposta = INF;

        while (heap_size > 0) {
            State atual = pop();
            int d = atual.dist;
            int u = atual.u;
            int ult_letra = atual.ult_letra;

            if (d > dist[u][ult_letra]) continue;

            if (u == id_destino) {
                resposta = d;
                break;
            }

            for (int e = head[u]; e != -1; e = next_edge[e]) {
                int v = to[e];
                int w = weight[e];
                int l = letter[e];

                // Não permite repetir a letra inicial da palavra anterior
                if (l == ult_letra) continue;

                if (dist[u][ult_letra] + w < dist[v][l]) {
                    dist[v][l] = dist[u][ult_letra] + w;
                    push(dist[v][l], v, l);
                }
            }
        }

        if (resposta == INF) {
            printf("impossivel\n");
        } else {
            printf("%d\n", resposta);
        }
    }
    return 0;
}
