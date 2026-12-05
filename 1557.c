/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 05/12/2026
Objetivo    : Construir uma matriz quadrada com potências de 2, utilizando alocação dinâmica e aritmética de ponteiros estrita (sem colchetes []).
Dificuldade : Formatação correta de alinhamento e gestão de ponteiros para ponteiros.
Uso de IA   : Correção do código para remover mensagens de texto externas e garantir a saída exata exigida pelo Beecrowd.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int n;

    while (scanf("%d", &n) && n != 0) {
        // Alocação dinâmica da matriz usando ponteiro para ponteiro (sem [])
        long long **matriz = (long long**)malloc(n * sizeof(long long*));
        for (int i = 0; i < n; i++) {
            *(matriz + i) = (long long*)malloc(n * sizeof(long long));
        }

        // Preenchimento da matriz com as potências
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                *(*(matriz + i) + j) = (long long)pow(2, i + j);
            }
        }

        // Determina a largura do maior número (canto inferior direito) para o alinhamento
        long long maior = *(*(matriz + n - 1) + n - 1);
        int largura = 0;
        while (maior > 0) {
            largura++;
            maior /= 10;
        }

        // Impressão da matriz formatada estritamente conforme o Beecrowd
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j == 0) {
                    printf("%*lld", largura, *(*(matriz + i) + j));
                } else {
                    printf(" %*lld", largura, *(*(matriz + i) + j));
                }
            }
            printf("\n");
        }
        printf("\n");

        // Liberação da memória alocada dinamicamente
        for (int i = 0; i < n; i++) {
            free(*(matriz + i));
        }
        free(matriz);
    }

    return 0;
}
