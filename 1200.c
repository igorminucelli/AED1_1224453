/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 05/12/2026
Objetivo    : Implementar operações em Árvore Binária de Pesquisa (ABP), incluindo inserção, busca e percursos (Infixa, Prefixa e Posfixa).
Dificuldade : Gerenciamento de comandos dinâmicos via entrada padrão e controle de espaçamento nas impressões.
Uso de IA   : Auxílio na estruturação das operações de ABP, lógica de busca e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Estrutura do nó da árvore binária */
typedef struct No {
    char valor;
    struct No *esq;
    struct No *dir;
} No;

/* Função para criar um novo nó */
No* criarNo(char valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* Função para inserir um caractere na ABP */
No* inserir(No* raiz, char valor) {
    if (raiz == NULL) {
        return criarNo(valor);
    }
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else {
        raiz->dir = inserir(raiz->dir, valor);
    }
    return raiz;
}

/* Função para buscar um caractere na ABP */
int pesquisar(No* raiz, char valor) {
    if (raiz == NULL) return 0;
    if (raiz->valor == valor) return 1;
    if (valor < raiz->valor) {
        return pesquisar(raiz->esq, valor);
    } else {
        return pesquisar(raiz->dir, valor);
    }
}

/* Variável auxiliar para controlar os espaços na saída */
int primeiro;

/* Percursos da árvore com controle de espaçamento */
void emOrdem(No* raiz) {
    if (raiz == NULL) return;
    emOrdem(raiz->esq);
    if (!primeiro) printf(" ");
    printf("%c", raiz->valor);
    primeiro = 0;
    emOrdem(raiz->dir);
}

void preOrdem(No* raiz) {
    if (raiz == NULL) return;
    if (!primeiro) printf(" ");
    printf("%c", raiz->valor);
    primeiro = 0;
    preOrdem(raiz->esq);
    preOrdem(raiz->dir);
}

void posOrdem(No* raiz) {
    if (raiz == NULL) return;
    posOrdem(raiz->esq);
    posOrdem(raiz->dir);
    if (!primeiro) printf(" ");
    printf("%c", raiz->valor);
    primeiro = 0;
}

int main() {
    char comando[10];
    char val;
    No* raiz = NULL;

    /* Leitura dos comandos até o fim do arquivo (EOF) */
    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            scanf(" %c", &val);
            raiz = inserir(raiz, val);
        } 
        else if (strcmp(comando, "INFIXA") == 0) {
            primeiro = 1;
            emOrdem(raiz);
            printf("\n");
        } 
        else if (strcmp(comando, "PREFIXA") == 0) {
            primeiro = 1;
            preOrdem(raiz);
            printf("\n");
        } 
        else if (strcmp(comando, "POSFIXA") == 0) {
            primeiro = 1;
            posOrdem(raiz);
            printf("\n");
        } 
        else if (strcmp(comando, "P") == 0) {
            scanf(" %c", &val);
            if (pesquisar(raiz, val)) {
                printf("%c existe\n", val);
            } else {
                printf("%c nao existe\n", val);
            }
        }
    }

    return 0;
}
