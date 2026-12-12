#include <stdint.h> 
#include <stdlib.h>

#include "uf.h"

struct uniao_busca {
    int *pai;            
    int *tam; 
    int n;      
    int grupos; 
};

static int valido(const UnionFind *uf, int p)
{
    return uf != NULL && p >= 0 && p < uf->n;
}

UnionFind *uf_cria(int n)
{
    UnionFind *uf;

    if (n <= 0 || (size_t)n > SIZE_MAX / sizeof(int))
        return NULL;

    uf = malloc(sizeof *uf);
    if (uf == NULL)
        return NULL;

    uf->pai = malloc((size_t)n * sizeof *uf->pai);
    uf->tam = malloc((size_t)n * sizeof *uf->tam);
    if (uf->pai == NULL || uf->tam == NULL) {
        free(uf->pai); 
        free(uf->tam);
        free(uf);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        uf->pai[i] = i;
        uf->tam[i] = 1;
    }
    uf->n = n;
    uf->grupos = n;
    return uf;
}

void uf_libera(UnionFind *uf)
{
    if (uf == NULL)
        return;
    free(uf->pai);
    free(uf->tam);
    free(uf);
}

int uf_encontrar(UnionFind *uf, int p)
{
    int raiz;

    if (!valido(uf, p))
        return -1;

    raiz = p;
    while (raiz != uf->pai[raiz]) 
        raiz = uf->pai[raiz];

    while (p != raiz) { 
        int pai_antigo = uf->pai[p];
        uf->pai[p] = raiz;
        p = pai_antigo;
    }
    return raiz;
}


int uf_unir(UnionFind *uf, int p, int q)
{
    int rp, rq;

    if (!valido(uf, p) || !valido(uf, q))
        return -1;

    rp = uf_encontrar(uf, p);
    rq = uf_encontrar(uf, q);
    if (rp == rq) 
        return 0;

    if (uf->tam[rp] < uf->tam[rq]) { 
        uf->pai[rp] = rq;
        uf->tam[rq] += uf->tam[rp];
    } else { 
        uf->pai[rq] = rp;
        uf->tam[rp] += uf->tam[rq];
    }
    uf->grupos--;
    return 1;
}

int uf_conectados(UnionFind *uf, int p, int q)
{
    int rp, rq;

    if (!valido(uf, p) || !valido(uf, q))
        return -1;

    rp = uf_encontrar(uf, p);
    rq = uf_encontrar(uf, q);
    return rp == rq;
}

int uf_num_grupos(const UnionFind *uf)
{
    return uf == NULL ? 0 : uf->grupos;
}

void uf_imprime(const UnionFind *uf, FILE *saida)
{
    int larg = 1; 

    if (uf == NULL || saida == NULL)
        return;

    for (int x = uf->n; x >= 10; x /= 10)
        larg++;

    fprintf(saida, "      i:");
    for (int i = 0; i < uf->n; i++)
        fprintf(saida, " %*d", larg, i);

    fprintf(saida, "\n    pai:");
    for (int i = 0; i < uf->n; i++)
        fprintf(saida, " %*d", larg, uf->pai[i]);

    fprintf(saida, "\n    tam:");
    for (int i = 0; i < uf->n; i++) {
        if (uf->pai[i] == i)
            fprintf(saida, " %*d", larg, uf->tam[i]);
        else
            fprintf(saida, " %*s", larg, "-"); 
    }
    fprintf(saida, "\n");
}
