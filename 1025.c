/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 05/12/2026
Objetivo    : Resolver o problema Beecrowd 1025 (Onde está o Mármore?) ordenando um vetor de mármores e utilizando busca binária para encontrar a primeira ocorrência de cada consulta.
Dificuldade : Ordenação e busca binária adaptada para elementos duplicados.
Uso de IA   : Auxílio na estruturação da solução em C com o cabeçalho personalizado.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

// Função de comparação para o qsort (ordem crescente)
int comparar(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

// Busca binária modificada para encontrar estritamente a PRIMEIRA ocorrência (índice 0-based)
int buscar_primeiro(int v[], int n, int x) {
    int esq = 0, dir = n - 1;
    int resultado = -1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        if (v[meio] == x) {
            resultado = meio;
            dir = meio - 1; // Continua buscando à esquerda para garantir que é a primeira aparição
        } else if (v[meio] < x) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }
    return resultado;
}

int main() {
    int n, q;
    int caso = 1;

    while (scanf("%d %d", &n, &q) == 2 && (n != 0 || q != 0)) {
        int v[10005];

        for (int i = 0; i < n; i++) {
            scanf("%d", &v[i]);
        }

        // Ordena o vetor para permitir a busca binária
        qsort(v, n, sizeof(int), comparar);

        printf("CASE# %d:\n", caso++);

        for (int i = 0; i < q; i++) {
            int consulta;
            scanf("%d", &consulta);

            int pos = buscar_primeiro(v, n, consulta);

            if (pos != -1) {
                // A saída exige índice 1-based (posição humana)
                printf("%d found at %d\n", consulta, pos + 1);
            } else {
                printf("%d not found\n", consulta);
            }
        }
    }

    return 0;
}
