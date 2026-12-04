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

Quadtree* Criar_no(){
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
        q = Criar_no();
        q->cor = s.matriz[s.linha_inicio][s.coluna_inicio];
    }
    else{
        s.tamanho = s.tamanho / 2;
        q = Criar_no();
        if(q == NULL) { return NULL; }
        q->noroeste = Criar_Quadtree(s.matriz, s.linha_inicio, s.coluna_inicio, s.tamanho);
        q->nordeste = Criar_Quadtree(s.matriz, s.linha_inicio, s.coluna_inicio + s.tamanho, s.tamanho);
        q->sudoeste = Criar_Quadtree(s.matriz, s.linha_inicio + s.tamanho, s.coluna_inicio, s.tamanho);
        q->sudeste = Criar_Quadtree(s.matriz, s.linha_inicio + s.tamanho, s.coluna_inicio + s.tamanho, s.tamanho);
    }
    return q;
}

int Contar_nos(Quadtree *q){
    if(q == NULL) { return 0; }
    
    return 1 + Contar_nos(q->nordeste) + Contar_nos(q->noroeste)
     + Contar_nos(q->sudeste) + Contar_nos(q->sudoeste);
}

int Contar_folhas(Quadtree *q){
    if(q == NULL) { return 0; }
    if(q->cor != -1) { return 1; }


    return Contar_folhas(q->nordeste) + Contar_folhas(q->noroeste)
        + Contar_folhas(q->sudeste) + Contar_folhas(q->sudoeste);
}

void Liberar_Quadtree(Quadtree *q){
    if(q == NULL) { return; }

    Liberar_Quadtree(q->nordeste);
    Liberar_Quadtree(q->noroeste);
    Liberar_Quadtree(q->sudeste);
    Liberar_Quadtree(q->sudoeste);
    free(q);
}