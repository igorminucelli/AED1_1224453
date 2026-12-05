/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 05/12/2026
Objetivo    : Recuperar o percurso posfixo de uma árvore binária dados os percursos prefixo e infixo.
Dificuldade : Manipulação de strings e recursividade para mapeamento dos índices das subárvores.
Uso de IA   : Auxílio na estruturação do algoritmo de reconstrução de árvore para o problema 1191 e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

/* Função recursiva para encontrar e imprimir o percurso posfixo */
void geraPosFixa(char *prefixo, char *infixo, int inicioInfixo, int fimInfixo, int *indicePre) {
    if (inicioInfixo > fimInfixo) {
        return;
    }

    /* O elemento atual do prefixo é a raiz da subárvore atual */
    char raiz = prefixo[*indicePre];
    (*indicePre)++;

    /* Se encontrou um nó folha único, não há subárvores */
    if (inicioInfixo == fimInfixo) {
        printf("%c", raiz);
        return;
    }

    /* Procura a posição da raiz dentro do percurso infixo */
    int i;
    for (i = inicioInfixo; i <= fimInfixo; i++) {
        if (infixo[i] == raiz) {
            break;
        }
    }

    /* Percorre a subárvore esquerda */
    geraPosFixa(prefixo, infixo, inicioInfixo, i - 1, indicePre);

    /* Percorre a subárvore direita */
    geraPosFixa(prefixo, infixo, i + 1, fimInfixo, indicePre);

    /* Visita a raiz por último (pós-ordem) */
    printf("%c", raiz);
}

int main() {
    char prefixo[60], infixo[60];
    
    /* Lê os pares de strings (prefixo e infixo) até o final do arquivo (EOF) */
    while (scanf("%s %s", prefixo, infixo) == 2) {
        int indicePre = 0;
        int n = strlen(prefixo);
        
        geraPosFixa(prefixo, infixo, 0, n - 1, &indicePre);
        printf("\n");
    }

    return 0;
}
