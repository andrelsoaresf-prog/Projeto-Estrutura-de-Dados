#include <stdio.h>
#include <stdlib.h>
#include "Quadtree.h"

int Eh_Potencia_De_2(int n) {
    if (n <= 0) return 0;
    while (n > 1) {
        if (n % 2 != 0) return 0;
        n = n / 2;
    }
    return 1;
}

void Imprimir_Matriz(int **matriz, int N) {
    if (matriz == NULL) {
        printf("Erro ao imprimir matriz.\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matriz[i][j]);
        }
        printf("\n");
    }
}

size_t Memoria_Matriz(int **m, int N) {
    if (m == NULL) { return 0; }
    return (N * N * sizeof(int)) + (N * sizeof(int *));
}

int** Alocar_Matriz(int N) {
    int **m = malloc(N * sizeof(int *));
    if (m == NULL) {
        return NULL;
    }

    for (int i = 0; i < N; i++) {
        m[i] = malloc(N * sizeof(int));
        if (m[i] == NULL) {
            for (int k = 0; k < i; k++) {
                free(m[k]);
            }
            free(m);
            return NULL;
        }
    }
    return m;
}

void Liberar_Matriz(int **m, int N) {
    if (m == NULL) return;
    for (int i = 0; i < N; i++) {
        free(m[i]);
    }
    free(m);
}

int main() {
    int N;
    printf("Digite a dimensao N da matriz (potencia de 2): ");
    if (scanf("%d", &N) != 1 || !Eh_Potencia_De_2(N)) {
        printf("Erro: N deve ser uma potencia de 2 maior que zero.\n");
        return 1;
    }

    int **matriz = Alocar_Matriz(N);
    if (matriz == NULL) {
        printf("Erro de alocacao de memoria.\n");
        return 1;
    }

    printf("Digite os valores da matriz (%dx%d com 0 e 1):\n", N, N);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (scanf("%d", &matriz[i][j]) != 1 || (matriz[i][j] != 0 && matriz[i][j] != 1)) {
                printf("Erro: a matriz deve conter apenas 0 ou 1.\n");
                Liberar_Matriz(matriz, N);
                return 1;
            }
        }
    }

    printf("\n|Matriz Original|\n");
    Imprimir_Matriz(matriz, N);

    Quadtree *raiz = Criar_Quadtree(matriz, 0, 0, N);

    printf("\nQuantidade de nos: %d\n", Contar_Nos(raiz));
    printf("Quantidade de folhas: %d\n", Contar_Folhas(raiz));

    int **matriz_reconstruida = Alocar_Matriz(N);
    if (matriz_reconstruida != NULL && Reconstruir_Matriz(raiz, matriz_reconstruida, 0, 0, N)) {
        printf("\n|Matriz Reconstruida|\n");
        Imprimir_Matriz(matriz_reconstruida, N);
    }

    size_t tamanho_quadtree = Memoria_Quadtree(raiz);
    size_t tamanho_matriz = Memoria_Matriz(matriz, N);

    printf("Memoria ocupada pela Quadtree: %zu bytes\n", tamanho_quadtree);
    printf("Memoria ocupada pela Matriz: %zu bytes\n", tamanho_matriz);

    Liberar_Matriz(matriz, N);
    Liberar_Matriz(matriz_reconstruida, N);
    Liberar_Quadtree(raiz);

    return 0;
}