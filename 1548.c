/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 05/12/2026
Objetivo    : Resolver o problema Beecrowd 1548 (Fila do Recreio) determinando quantos alunos não precisaram trocar de posição após a ordenação decrescente da fila.
Dificuldade : Ordenação de vetores e comparação de posições originais com posições ordenadas.
Uso de IA   : Auxílio na estruturação da solução em C com o cabeçalho personalizado.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int comparar(const void *a, const void *b) {
    return (*(int *)b - *(int *)a); // Ordem decrescente
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        int m;
        scanf("%d", &m);

        int original[1005];
        int ordenado[1005];

        for (int i = 0; i < m; i++) {
            scanf("%d", &original[i]);
            ordenado[i] = original[i];
        }

        // Ordena o vetor de notas em ordem decrescente
        qsort(ordenado, m, sizeof(int), comparar);

        // Conta quantos alunos mantiveram a mesma posição
        int nao_mudaram = 0;
        for (int i = 0; i < m; i++) {
            if (original[i] == ordenado[i]) {
                nao_mudaram++;
            }
        }

        printf("%d\n", nao_mudaram);
    }

    return 0;
}
