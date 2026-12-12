#ifndef UF_H
#define UF_H

#include <stdio.h>

typedef struct uniao_busca UnionFind;

UnionFind *uf_cria(int n);
void uf_libera(UnionFind *uf);
int uf_encontrar(UnionFind *uf, int p);
int uf_unir(UnionFind *uf, int p, int q);
int uf_conectados(UnionFind *uf, int p, int q);
int uf_num_grupos(const UnionFind *uf);
void uf_imprime(const UnionFind *uf, FILE *saida);
void uf_imprime_grupos(UnionFind *uf, FILE *saida);

#endif