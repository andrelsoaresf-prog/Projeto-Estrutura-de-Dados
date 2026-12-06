#ifndef QUADTREE_H_
#define QUADTREE_H_

typedef struct No Quadtree;

Quadtree* Criar_Quadtree(int **matriz, int linha_inicio, int coluna_inicio, int tamanho);
int Contar_Nos(Quadtree *q);
int Contar_Folhas(Quadtree *q);
void Liberar_Quadtree(Quadtree *q);
void Reconstruir_Matriz(Quadtree *q, int **matriz, int linha_inicio, int coluna_inicio, int tamanho);

#endif