/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 05/12/2026
Objetivo    : Resolver o problema Beecrowd 1162 (Train Swapping) contando o número mínimo de trocas (inversões) necessárias para ordenar os vagões de um trem utilizando o Bubble Sort.
Dificuldade : Contagem de inversões em um vetor usando elementos adjacentes.
Uso de IA   : Auxílio na estruturação da solução em C com o cabeçalho personalizado.
-------------------------------------------------------------------------- */

#include <stdio.h>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        int l;
        scanf("%d", &l);
        
        int v[55];
        for (int i = 0; i < l; i++) {
            scanf("%d", &v[i]);
        }

        int swaps = 0;
        // Bubble Sort para contar o número de trocas (inversões) necessárias
        for (int i = 0; i < l; i++) {
            for (int j = 0; j < l - 1; j++) {
                if (v[j] > v[j + 1]) {
                    int temp = v[j];
                    v[j] = v[j + 1];
                    v[j + 1] = temp;
                    swaps++;
                }
            }
        }

        printf("Optimal train swapping takes %d swaps.\n", swaps);
    }

    return 0;
}
