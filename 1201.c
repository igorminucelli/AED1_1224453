/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 05/12/2026
Objetivo    : Implementar operações completas em Árvore Binária de Pesquisa (ABP) com inteiros, incluindo inserção, busca, remoção e percursos.
Dificuldade : Ajustes na leitura de comandos e robustez na remoção de nós.
Uso de IA   : Auxílio na estruturação das operações de ABP e lógica de remoção de nós.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No* criar_no(int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No* inserir(No* raiz, int valor) {
    if (raiz == NULL) {
        return criar_no(valor);
    }
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }
    return raiz;
}

bool buscar(No* raiz, int valor) {
    if (raiz == NULL) return false;
    if (valor == raiz->valor) return true;
    if (valor < raiz->valor) return buscar(raiz->esq, valor);
    return buscar(raiz->dir, valor);
}

// Encontra o maior nó da subárvore esquerda (antecessor)
No* encontrar_maximo(No* raiz) {
    while (raiz->dir != NULL) {
        raiz = raiz->dir;
    }
    return raiz;
}

No* remover(No* raiz, int valor) {
    if (raiz == NULL) return NULL;

    if (valor < raiz->valor) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        // Caso 1: Nó folha ou com apenas 1 filho
        if (raiz->esq == NULL) {
            No* temp = raiz->dir;
            free(raiz);
            return temp;
        } else if (raiz->dir == NULL) {
            No* temp = raiz->esq;
            free(raiz);
            return temp;
        }

        // Caso 2: Nó com 2 filhos -> substitui pelo maior da esquerda
        No* temp = encontrar_maximo(raiz->esq);
        raiz->valor = temp->valor;
        raiz->esq = remover(raiz->esq, temp->valor);
    }
    return raiz;
}

// Flag 'primeiro' controla o espaçamento para evitar espaço no final da linha
void infixa(No* raiz, bool* primeiro) {
    if (raiz == NULL) return;
    infixa(raiz->esq, primeiro);
    if (!(*primeiro)) printf(" ");
    printf("%d", raiz->valor);
    *primeiro = false;
    infixa(raiz->dir, primeiro);
}

void prefixa(No* raiz, bool* primeiro) {
    if (raiz == NULL) return;
    if (!(*primeiro)) printf(" ");
    printf("%d", raiz->valor);
    *primeiro = false;
    prefixa(raiz->esq, primeiro);
    prefixa(raiz->dir, primeiro);
}

void posfixa(No* raiz, bool* primeiro) {
    if (raiz == NULL) return;
    posfixa(raiz->esq, primeiro);
    posfixa(raiz->dir, primeiro);
    if (!(*primeiro)) printf(" ");
    printf("%d", raiz->valor);
    *primeiro = false;
}

int main() {
    No* raiz = NULL;
    char comando[15];
    int valor;

    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        } else if (strcmp(comando, "P") == 0) {
            scanf("%d", &valor);
            if (buscar(raiz, valor)) {
                printf("%d existe\n", valor);
            } else {
                printf("%d nao existe\n", valor);
            }
        } else if (strcmp(comando, "R") == 0) {
            scanf("%d", &valor);
            raiz = remover(raiz, valor);
        } else if (strcmp(comando, "INFIXA") == 0) {
            if (raiz != NULL) {
                bool primeiro = true;
                infixa(raiz, &primeiro);
                printf("\n");
            }
        } else if (strcmp(comando, "PREFIXA") == 0) {
            if (raiz != NULL) {
                bool primeiro = true;
                prefixa(raiz, &primeiro);
                printf("\n");
            }
        } else if (strcmp(comando, "POSFIXA") == 0) {
            if (raiz != NULL) {
                bool primeiro = true;
                posfixa(raiz, &primeiro);
                printf("\n");
            }
        }
    }

    return 0;
}
