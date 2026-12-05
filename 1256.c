/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Igor Aparecido Minucelli Pinto
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1256
Data        : 05/12/2026
Objetivo    : Resolver o problema Beecrowd 1256 (Tabelas Hash) implementando uma tabela hash com encadeamento exterior (listas encadeadas) para armazenar chaves e gerenciar colisões.
Dificuldade : Implementação de tabelas hash e listas encadeadas em C.
Uso de IA   : Auxílio na estruturação da solução em C com o cabeçalho personalizado.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

// Estrutura para o nó da lista encadeada (tratamento de colisão por encadeamento exterior)
typedef struct No {
    int valor;
    struct No* prox;
} No;

// Estrutura para representar cada posição da tabela hash
typedef struct {
    No* inicio;
} Lista;

// Função para inserir um elemento no final da lista encadeada da posição correspondente
void inserir(Lista* l, int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->valor = valor;
    novo->prox = NULL;

    if (l->inicio == NULL) {
        l->inicio = novo;
    } else {
        No* atual = l->inicio;
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }
}

// Função para liberar a memória alocada das listas encadeadas
void liberar(No* no) {
    while (no != NULL) {
        No* temp = no;
        no = no->prox;
        free(temp);
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    for (int t = 0; t < n; t++) {
        int m, c;
        scanf("%d %d", &m, &c);

        // Aloca dinamicamente o vetor da tabela hash de tamanho M
        Lista* tabela = (Lista*)calloc(m, sizeof(Lista));

        // Lê e insere cada chave na posição correta calculada pela função hash (chave % M)
        for (int i = 0; i < c; i++) {
            int chave;
            scanf("%d", &chave);
            int indice = chave % m;
            inserir(&tabela[indice], chave);
        }

        // Imprime uma linha em branco entre os casos de teste (exceto antes do primeiro)
        if (t > 0) {
            printf("\n");
        }

        // Exibe o conteúdo de cada endereço da tabela hash
        for (int i = 0; i < m; i++) {
            printf("%d -> ", i);
            No* atual = tabela[i].inicio;
            while (atual != NULL) {
                printf("%d -> ", atual->valor);
                atual = atual->prox;
            }
            printf("\\\n");
            liberar(tabela[i].inicio);
        }

        free(tabela);
    }

    return 0;
}
