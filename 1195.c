/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 05/12/2026
Objetivo    : Construir uma Árvore Binária de Busca (BST) e realizar os percursos pré-ordem, em-ordem e pós-ordem.
Dificuldade : Nenhuma
Uso de IA   : Inclusão do cabeçalho padrão e ajuste no rótulo do percurso infixo para conformidade com o Beecrowd.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct no{
    int valor;
    struct no* esquerda;
    struct no* direita;
}no;

no* inicializar(int valor){
    no* novo = malloc(sizeof(no));
    novo->valor = valor;
    novo->direita = NULL;
    novo->esquerda = NULL;
    return novo;
}
no* inserir(no* raiz, int valor){
    if(raiz == NULL){
        return inicializar(valor);
    }
    if(valor < raiz->valor){
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }
    else if(valor > raiz->valor){
        raiz->direita = inserir(raiz->direita, valor);
    }
    return raiz;
}
void pre(no* raiz){
    if (raiz == NULL) return;
    printf(" %d", raiz->valor);
    pre(raiz->esquerda);
    pre(raiz->direita);
}
void in(no* raiz){
    if (raiz == NULL) return;
    in(raiz->esquerda);
    printf(" %d", raiz->valor);
    in(raiz->direita);
}
void post(no* raiz){
    if (raiz == NULL) return;
    post(raiz->esquerda);
    post(raiz->direita);
    printf(" %d", raiz->valor);
}
void liberar(no* raiz){
    if (raiz == NULL) return;
    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz);
}

int main(){
    int n, r, casos;
    scanf("%d", &r);
    for(int i = 0; i < r; i++){
        no* raiz = NULL;
        scanf("%d", &casos);
        for(int j = 0; j < casos; j++){
            scanf("%d", &n);
            raiz = inserir(raiz, n);
        }
        
        printf("Case %d:\n", i + 1);
        printf("Pre.:");
        pre(raiz);
        printf("\nIn..:");
        in(raiz);
        printf("\nPost:");
        post(raiz);
        printf("\n\n");
    }
    return 0;
}
