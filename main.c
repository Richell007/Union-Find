#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "uf.h"

static void erro(const char *formato, ...)
{
    va_list args;

    fflush(stdout);
    fputs("Erro: ", stderr);
    va_start(args, formato);
    vfprintf(stderr, formato, args);
    va_end(args);
    fputc('\n', stderr);
}

static void mostra_ajuda_comandos(void)
{
    printf("Comandos disponiveis:\n");
    printf("  u a b  -> une os elementos a e b (uf_unir)\n");
    printf("  c x y  -> verifica se x e y estao conectados (uf_conectados)\n");
    printf("  f x    -> encontra a raiz de x (uf_encontrar)\n");
    printf("  g      -> lista os conjuntos atuais\n");
    printf("  v      -> mostra vetores pai[] e tam[]\n");
    printf("  h      -> mostra estes comandos\n");
    printf("  s      -> sair do programa\n");
}

static int ler_inteiro(FILE *f, int *valor)
{
    char token[64];
    char *inicio = token;
    char *fim;
    long long v;

    if (fscanf(f, "%63s", token) != 1)
        return 0;
    if (strlen(token) == sizeof token - 1)
        return 0;

    if (strncmp(inicio, "\xEF\xBB\xBF", 3) == 0)
        inicio += 3;

    errno = 0;
    v = strtoll(inicio, &fim, 10);
    if (fim == inicio || *fim != '\0' || errno == ERANGE || v < INT_MIN ||
        v > INT_MAX)
        return 0;

    *valor = (int)v;
    return 1;
}

static void limpar_resto_linha(FILE *f)
{
    int ch;

    while ((ch = fgetc(f)) != EOF && ch != '\n') {
    }
}

static int ler_indice_valido(FILE *f, int n, int *elem)
{
    if (!ler_inteiro(f, elem)) {
        erro("valor inteiro invalido.");
        limpar_resto_linha(f);
        return 0;
    }
    if (*elem < 0 || *elem >= n) {
        erro("indice %d fora do intervalo [0, %d].", *elem, n - 1);
        limpar_resto_linha(f);
        return 0;
    }
    return 1;
}

int main(void)
{
    int n;
    UnionFind *uf;
    char cmd[16];

    printf("Digite a quantidade de elementos N (indices de 0 a N-1): ");
    fflush(stdout);

    if (!ler_inteiro(stdin, &n) || n < 1) {
        erro("N deve ser um inteiro >= 1.");
        return EXIT_FAILURE;
    }

    uf = uf_cria(n);
    if (uf == NULL) {
        erro("falha ao alocar memoria para %d elementos.", n);
        return EXIT_FAILURE;
    }

    printf("\nEstrutura criada com %d elementos (0..%d) e %d grupos.\n\n", n,
           n - 1, uf_num_grupos(uf));
    mostra_ajuda_comandos();

    while (1) {
        printf("\nO que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: ");
        fflush(stdout);

        if (fscanf(stdin, "%15s", cmd) != 1)
            break;

        if (strcmp(cmd, "s") == 0) {
            break;
        } else if (strcmp(cmd, "h") == 0) {
            mostra_ajuda_comandos();
        } else if (strcmp(cmd, "u") == 0) {
            int a, b, uniu;
            if (!ler_indice_valido(stdin, n, &a) ||
                !ler_indice_valido(stdin, n, &b))
                continue;
            uniu = uf_unir(uf, a, b);
            printf("unir(%d, %d) -> %s | grupos restantes: %d\n", a, b,
                   uniu ? "uniu" : "ja estavam no mesmo grupo",
                   uf_num_grupos(uf));
        } else if (strcmp(cmd, "c") == 0) {
            int x, y;
            if (!ler_indice_valido(stdin, n, &x) ||
                !ler_indice_valido(stdin, n, &y))
                continue;
            printf("conectados(%d, %d) -> %s\n", x, y,
                   uf_conectados(uf, x, y) ? "SIM" : "NAO");
        } else if (strcmp(cmd, "f") == 0) {
            int x, raiz;
            if (!ler_indice_valido(stdin, n, &x))
                continue;
            raiz = uf_encontrar(uf, x);
            printf("find(%d) -> raiz %d\n", x, raiz);
        } else if (strcmp(cmd, "g") == 0) {
            uf_imprime_grupos(uf, stdout);
        } else if (strcmp(cmd, "v") == 0) {
            uf_imprime(uf, stdout);
        } else {
            erro("comando desconhecido '%s'. Digite 'h' para ver os comandos.",
                 cmd);
            limpar_resto_linha(stdin);
        }
    }

    printf("\nEncerrando. Grupos finais: %d\n", uf_num_grupos(uf));
    uf_libera(uf);
    return EXIT_SUCCESS;
}