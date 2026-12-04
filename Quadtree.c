#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int **matriz;
    int linha_inicio;
    int coluna_inicio;
    int tamanho;
} Submatriz;

typedef struct No{
    int cor;
    struct No *nordeste;
    struct No *noroeste;
    struct No *sudoeste;
    struct No *sudeste;
} Quadtree;