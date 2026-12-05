/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Igor Aparecido Minucelli Pinto>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/2448
Data        :05/12/2026
Objetivo    : Calcular o tempo total gasto por um carteiro para entregar M encomendas em casas ordenadas, utilizando busca binária.
Dificuldade : <<<Entender que precisava de um caso de segurança.>>>
Uso de IA   : <<<Auxílio na estruturação do algoritmo de busca binária para localização eficiente das casas e formatação do cabeçalho.>>>
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

/* Função de busca binária para encontrar o índice da casa no vetor ordenado */
int busca_binaria(int v[], int n, int x) {
    int ini = 0, fim = n - 1;
    while (ini <= fim) {
        int meio = ini + (fim - ini) / 2;
        if (v[meio] == x)
            return meio;
        else if (v[meio] < x)
            ini = meio + 1;
        else
            fim = meio - 1;
    }
    return -1; // Caso de segurança (pela garantia do problema, a casa sempre existe)
}

int main() {
    int n, m;
    
    /* Leitura do número de casas (N) e de encomendas (M) */
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int casas[45000];
    
    /* Leitura dos números das casas em ordem estritamente crescente */
    for (int i = 0; i < n; i++) {
        scanf("%d", &casas[i]);
    }

    long long tempo_total = 0;
    int pos_atual = 0; // O carteiro começa na primeira casa (índice 0)

    /* Processamento de cada encomenda na ordem em que chegaram */
    for (int i = 0; i < m; i++) {
        int casa_destino;
        scanf("%d", &casa_destino);

        // Encontra a posição (índice) da casa de destino usando busca binária
        int pos_destino = busca_binaria(casas, n, casa_destino);

        // O tempo gasto é a distância absoluta entre a posição atual e a de destino
        int diferenca = pos_destino - pos_atual;
        if (diferenca < 0) {
            diferenca = -diferenca;
        }

        // Acumula o tempo e atualiza a posição atual do carteiro
        tempo_total += diferenca;
        pos_atual = pos_destino;
    }

    /* Exibe o tempo total gasto */
    printf("%lld\n", tempo_total);

    return 0;
}
