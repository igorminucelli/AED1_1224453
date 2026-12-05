/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1077
Data        : 05/12/2026
Objetivo    : Converter expressões da forma infixa para a forma posfixa utilizando o algoritmo de pilha (Shunting-yard).
Dificuldade : Gerenciamento de precedência de operadores e manipulação da pilha.
Uso de IA   : Auxílio na estruturação do algoritmo de conversão infixa para posfixa em C e correção do número do problema no cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* Função para definir a precedência dos operadores */
int prioridade(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

/* Função que realiza a conversão de infixa para posfixa */
void infixaParaPosfixa(char *infixa, char *posfixa) {
    char pilha[300];
    int topo = -1;
    int j = 0;

    for (int i = 0; infixa[i] != '\0' && infixa[i] != '\n' && infixa[i] != '\r'; i++) {
        char c = infixa[i];

        // Se o caractere for operando (letra ou número), vai direto para a saída
        if (isalnum(c)) {
            posfixa[j++] = c;
        } 
        // Se for parêntese esquerdo, empilha
        else if (c == '(') {
            pilha[++topo] = c;
        } 
        // Se for parêntese direito, desempilha até encontrar o parêntese esquerdo
        else if (c == ')') {
            while (topo >= 0 && pilha[topo] != '(') {
                posfixa[j++] = pilha[topo--];
            }
            if (topo >= 0 && pilha[topo] == '(') {
                topo--; // Remove o '(' da pilha
            }
        } 
        // Se for operador
        else {
            while (topo >= 0 && prioridade(pilha[topo]) >= prioridade(c)) {
                // O operador '^' possui associatividade à direita
                if (c == '^' && pilha[topo] == '^') break;
                posfixa[j++] = pilha[topo--];
            }
            pilha[++topo] = c;
        }
    }

    // Desempilha operadores restantes
    while (topo >= 0) {
        posfixa[j++] = pilha[topo--];
    }
    posfixa[j] = '\0';
}

int main() {
    int n;
    
    /* Leitura do número de casos de teste */
    if (scanf("%d", &n) != 1) return 0;
    
    char lixo[10];
    fgets(lixo, sizeof(lixo), stdin); // Limpa o buffer do teclado após o scanf

    /* Processa cada caso de teste */
    for (int i = 0; i < n; i++) {
        char infixa[350], posfixa[350];
        if (fgets(infixa, sizeof(infixa), stdin) != NULL) {
            infixaParaPosfixa(infixa, posfixa);
            printf("%s\n", posfixa);
        }
    }

    return 0;
}
