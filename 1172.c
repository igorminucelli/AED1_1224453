/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 05/12/2026
Objetivo    : Resolver o problema 1172 utilizando exclusivamente ponteiros e aritmética de ponteiros, sem o operador de colchetes ([]).
Dificuldade : Uso estrito de ponteiros e alocação dinâmica.
Uso de IA   : Reestruturação do código para usar ponteiros (`malloc` e aritmética de ponteiros) sem nenhum colchete.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    /* Alocação dinâmica para evitar declaração de vetor com colchetes */
    int *x = (int*)malloc(10 * sizeof(int));
    int *p = x;
    int i;

    /* Leitura e substituição utilizando aritmética de ponteiros */
    for (i = 0; i < 10; i++) {
        scanf("%d", p + i);
        if (*(p + i) <= 0) {
            *(p + i) = 1;
        }
    }

    /* Impressão utilizando aritmética de ponteiros */
    for (i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(p + i));
    }

    free(x);
    return 0;
}
