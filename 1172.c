/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 05/12/2026
Objetivo    : Ler um vetor de 10 elementos e substituir valores nulos ou negativos por 1.
Dificuldade : Manipulação básica de vetores e condicionais.
Uso de IA   : Implementação do algoritmo de substituição em vetor e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>

int main() {
    int x[10];
    int i;

    /* Leitura dos 10 valores do vetor */
    for (i = 0; i < 10; i++) {
        scanf("%d", &x[i]);
        
        /* Substitui valores nulos ou negativos por 1 */
        if (x[i] <= 0) {
            x[i] = 1;
        }
    }

    /* Impressão de cada elemento do vetor conforme formato exigido */
    for (i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, x[i]);
    }

    return 0;
}
