#include <stdio.h>
#include <stdlib.h>
#include "Quadtree.h"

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

Submatriz Criar_Submatriz(int **matriz, int linha_inicio, int coluna_inicio, int tamanho){
    Submatriz s;
    s.coluna_inicio = coluna_inicio;
    s.linha_inicio = linha_inicio;
    s.matriz = matriz;
    s.tamanho = tamanho;
    return s;
};

int Verifica_Homogeniedade(Submatriz s){
    if (s.matriz == NULL) { return 0; }

    int cor_base = s.matriz[s.linha_inicio][s.coluna_inicio];

    for(int i = s.linha_inicio; i < s.tamanho + s.linha_inicio; i++){
        for(int j = s.coluna_inicio; j < s.tamanho + s.coluna_inicio; j++){
            if(cor_base != s.matriz[i][j]) { return 0; }
        }
    }
    return 1;
}

Quadtree* Criar_No(){
    Quadtree *novo = (Quadtree *) malloc(sizeof(Quadtree));
    if( novo == NULL ){ return NULL; }
    novo->cor = -1;
    novo->nordeste = NULL;
    novo->noroeste = NULL;
    novo->sudeste = NULL;
    novo->sudoeste = NULL;
    return novo;
}

Quadtree* Criar_Quadtree(int **matriz, int linha_inicio, int coluna_inicio, int tamanho){
    Quadtree *q;
    Submatriz s = Criar_Submatriz(matriz, linha_inicio, coluna_inicio, tamanho);

    if(Verifica_Homogeniedade(s)){
        q = Criar_No();
        q->cor = s.matriz[s.linha_inicio][s.coluna_inicio];
    }
    else{
        s.tamanho = s.tamanho / 2;
        q = Criar_No();
        if(q == NULL) { return NULL; }
        q->noroeste = Criar_Quadtree(s.matriz, s.linha_inicio, s.coluna_inicio, s.tamanho);
        q->nordeste = Criar_Quadtree(s.matriz, s.linha_inicio, s.coluna_inicio + s.tamanho, s.tamanho);
        q->sudoeste = Criar_Quadtree(s.matriz, s.linha_inicio + s.tamanho, s.coluna_inicio, s.tamanho);
        q->sudeste = Criar_Quadtree(s.matriz, s.linha_inicio + s.tamanho, s.coluna_inicio + s.tamanho, s.tamanho);
    }
    return q;
}

int Contar_Nos(Quadtree *q){
    if(q == NULL) { return 0; }
    
    return 1 + Contar_Nos(q->nordeste) + Contar_Nos(q->noroeste)
     + Contar_Nos(q->sudeste) + Contar_Nos(q->sudoeste);
}

int Contar_Folhas(Quadtree *q){
    if(q == NULL) { return 0; }
    if(q->cor != -1) { return 1; }


    return Contar_Folhas(q->nordeste) + Contar_Folhas(q->noroeste)
        + Contar_Folhas(q->sudeste) + Contar_Folhas(q->sudoeste);
}

void Liberar_Quadtree(Quadtree *q){
    if(q == NULL) { return; }

    Liberar_Quadtree(q->nordeste);
    Liberar_Quadtree(q->noroeste);
    Liberar_Quadtree(q->sudeste);
    Liberar_Quadtree(q->sudoeste);
    free(q);
}

int Reconstruir_Matriz(Quadtree *q, int **matriz, int linha_inicio, int coluna_inicio, int tamanho){
    if(matriz == NULL || q == NULL) { return 0; }
    Submatriz s = Criar_Submatriz(matriz, linha_inicio, coluna_inicio, tamanho);

    if(q->cor != -1){
        for(int i = s.linha_inicio; i < s.linha_inicio + s.tamanho; i++){
            for(int j = s.coluna_inicio; j < s.coluna_inicio + s.tamanho; j++){
                s.matriz[i][j] = q->cor;
            }
        }
    }
    else{
        s.tamanho = s.tamanho / 2;
        Reconstruir_Matriz(q->noroeste, s.matriz, s.linha_inicio, s.coluna_inicio, s.tamanho);
        Reconstruir_Matriz(q->nordeste, s.matriz, s.linha_inicio, s.coluna_inicio + s.tamanho, s.tamanho);
        Reconstruir_Matriz(q->sudoeste, s.matriz, s.linha_inicio + s.tamanho, s.coluna_inicio, s.tamanho);
        Reconstruir_Matriz(q->sudeste, s.matriz, s.linha_inicio + s.tamanho, s.coluna_inicio + s.tamanho, s.tamanho);
    }

    return 1;
}


size_t Memoria_Quadtree(Quadtree *q, int escolha){
    if(escolha == 1){
        if(q == NULL) { return 0; }

        return sizeof(*q) + Memoria_Quadtree(q->nordeste, 1) + Memoria_Quadtree(q->noroeste, 1)
            + Memoria_Quadtree(q->sudeste, 1) + Memoria_Quadtree(q->sudoeste, 1);
    } else{
        return Contar_Nos(q) * sizeof(Quadtree);
    }
}