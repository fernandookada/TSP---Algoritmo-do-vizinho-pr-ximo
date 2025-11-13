#include <stdio.h>
#include <limits.h>

#define N 5 // número de cidades

// Função para encontrar o vizinho mais próximo não visitado
int encontrarVizinhoMaisProximo(int atual, int visitado[], int dist[N][N]) {
    int menorDist = INT_MAX;
    int proximo = -1;

    for (int i = 0; i < N; i++) {
        if (!visitado[i] && dist[atual][i] != 0 && dist[atual][i] < menorDist) {
            menorDist = dist[atual][i];
            proximo = i;
        }
    }

    return proximo;
}

int main() {
    // Matriz de distâncias entre as cidades
    int dist[N][N] = {
        {0, 8, 8, 6, 7},
        {8, 0, 12, 10, 11},
        {8, 12, 0, 5, 9},
        {6, 10, 5, 0, 15},
        {7, 11, 9, 15, 0}
    };

    int visitado[N] = {0};  // vetor que marca as cidades já visitadas
    int rota[N + 1];        // guarda a sequência da rota (com retorno ao início)
    int custoTotal = 0;

    int atual = 0; // cidade inicial
    visitado[atual] = 1;
    rota[0] = atual;

    printf("Cidade inicial: %d\n", atual);

    // percorre todas as cidades
    for (int i = 1; i < N; i++) {
        int proximo = encontrarVizinhoMaisProximo(atual, visitado, dist);

        if (proximo == -1) break; // segurança caso algo dê errado

        visitado[proximo] = 1;
        custoTotal += dist[atual][proximo];
        atual = proximo;
        rota[i] = atual;
    }

    // retorna à cidade inicial
    custoTotal += dist[atual][0];
    rota[N] = 0;

    // Exibe a rota final e o custo total
    printf("\nRota percorrida: ");
    for (int i = 0; i <= N; i++) {
        printf("%d ", rota[i]);
        if (i < N) printf("-> ");
    }

    printf("\n\nCusto total da rota: %d\n", custoTotal);

    return 0;
}