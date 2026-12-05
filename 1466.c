/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 05/12/2026
Objetivo    : Construir uma Árvore Binária de Busca (BST) e realizar o percurso em largura (Breadth-First Search).
Dificuldade : Implementação de uma estrutura de Fila para percorrer a árvore nível por nível.
Uso de IA   : Auxílio na estruturação da Fila em C para o percurso por largura e formatação do cabeçalho.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

/* Estrutura do nó da árvore binária */
typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

/* Estrutura de um nó da Fila (utilizada para o percurso por largura) */
typedef struct NoFila {
    No* arvoreNo;
    struct NoFila* prox;
} NoFila;

/* Estrutura da Fila */
typedef struct {
    NoFila *inicio, *fim;
} Fila;

/* Função para criar um novo nó da árvore */
No* criarNo(int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* Função para inserir um valor na Árvore Binária de Busca (BST) */
No* inserir(No* raiz, int valor) {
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

/* Funções da Fila */
Fila* criarFila() {
    Fila* f = (Fila*)malloc(sizeof(Fila));
    f->inicio = f->fim = NULL;
    return f;
}

int estaVazia(Fila* f) {
    return (f->inicio == NULL);
}

void enfileirar(Fila* f, No* arvoreNo) {
    NoFila* novo = (NoFila*)malloc(sizeof(NoFila));
    novo->arvoreNo = arvoreNo;
    novo->prox = NULL;
    if (f->fim == NULL) {
        f->inicio = f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }
}

No* desenfileirar(Fila* f) {
    if (estaVazia(f)) return NULL;
    NoFila* temp = f->inicio;
    No* arvoreNo = temp->arvoreNo;
    f->inicio = f->inicio->prox;
    if (f->inicio == NULL) {
        f->fim = NULL;
    }
    free(temp);
    return arvoreNo;
}

void liberarFila(Fila* f) {
    while (!estaVazia(f)) {
        desenfileirar(f);
    }
    free(f);
}

/* Função para liberar a memória da árvore recursivamente */
void liberarArvore(No* raiz) {
    if (raiz == NULL) return;
    liberarArvore(raiz->esq);
    liberarArvore(raiz->dir);
    free(raiz);
}

/* Percurso em Largura (Breadth-First Search / Nível por Nível) */
void percursoPorNivel(No* raiz) {
    if (raiz == NULL) return;

    Fila* f = criarFila();
    enfileirar(f, raiz);

    int primeiro = 1;

    while (!estaVazia(f)) {
        No* atual = desenfileirar(f);

        if (!primeiro) {
            printf(" ");
        }
        printf("%d", atual->valor);
        primeiro = 0;

        if (atual->esq != NULL) {
            enfileirar(f, atual->esq);
        }
        if (atual->dir != NULL) {
            enfileirar(f, atual->dir);
        }
    }
    liberarFila(f);
}

int main() {
    int c;
    if (scanf("%d", &c) != 1) return 0;

    for (int caso = 1; caso <= c; caso++) {
        int n;
        scanf("%d", &n);

        No* raiz = NULL;
        for (int i = 0; i < n; i++) {
            int val;
            scanf("%d", &val);
            raiz = inserir(raiz, val);
        }

        /* Impressão dos resultados conforme o formato do Beecrowd 1466 */
        printf("Case %d:\n", caso);
        percursoPorNivel(raiz);
        printf("\n\n"); // Linha em branco obrigatória após cada caso de teste (inclusive o último)

        liberarArvore(raiz);
    }

    return 0;
}
