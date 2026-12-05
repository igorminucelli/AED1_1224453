/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 05/12/2026
Objetivo    : Contar diamantes (<>) em strings utilizando uma estrutura de pilha baseada em ponteiros, sem uso de colchetes ([]).
Dificuldade : Manipulação de pilhas, ponteiros e percurso de strings via aritmética de ponteiros.
Uso de IA   : Implementação da solução com pilha baseada em ponteiros e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    while (n > 0) {
        // Alocação dinâmica para a string de entrada
        char *s = (char*)malloc(1005 * sizeof(char));
        scanf("%s", s);

        // Alocação dinâmica para a pilha usando ponteiro
        char *pilha = (char*)malloc(1005 * sizeof(char));
        int topo = -1;
        int diamantes = 0;

        char *p = s;
        // Percorre a string utilizando aritmética de ponteiros
        while (*p != '\0') {
            if (*p == '<') {
                topo++;
                *(pilha + topo) = '<';
            } else if (*p == '>') {
                if (topo >= 0) {
                    topo--;
                    diamantes++;
                }
            }
            p++;
        }

        printf("%d\n", diamantes);

        free(s);
        free(pilha);
        n--;
    }

    return 0;
}
