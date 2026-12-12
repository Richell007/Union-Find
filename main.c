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

static void mostra_uso(const char *programa)
{
    fprintf(stderr,
            "Uso: %s [-v] [arquivo]\n"
            "  -v       modo detalhado: mostra pai[] e tam[] a cada passo\n"
            "  arquivo  arquivo de entrada (se omitido, le da entrada padrao)\n",
            programa);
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

static int tem_dados_extras(FILE *f)
{
    char c;

    return fscanf(f, " %c", &c) == 1;
}


static int ler_par(FILE *f, int n, const char *tipo, int numero, int *a, int *b)
{
    if (!ler_inteiro(f, a) || !ler_inteiro(f, b)) {
        erro("nao foi possivel ler a %s %d (faltam dados ou ha um valor que "
             "nao e inteiro).",
             tipo, numero);
        return 0;
    }
    if (*a < 0 || *a >= n || *b < 0 || *b >= n) {
        erro("a %s %d usa elemento fora do intervalo [0, %d]: (%d, %d).", tipo,
             numero, n - 1, *a, *b);
        return 0;
    }
    return 1;
}

static int executar_ligacoes(UnionFind *uf, FILE *entrada, int n, int m,
                             int verboso)
{
    printf("\n--- Ligacoes (M = %d) ---\n", m);

    for (int i = 0; i < m; i++) {
        int a, b, uniu, grupos;

        if (!ler_par(entrada, n, "ligacao", i + 1, &a, &b))
            return 0;

        uniu = uf_unir(uf, a, b);
        grupos = uf_num_grupos(uf);

        printf("Ligacao %d: %d e %d -> %d %s%s\n", i + 1, a, b, grupos,
               grupos == 1 ? "grupo" : "grupos",
               uniu ? "" : " (ja estavam ligados)");
        if (verboso)
            uf_imprime(uf, stdout);
    }
    return 1;
}


static int executar_consultas(UnionFind *uf, FILE *entrada, int n, int verboso)
{
    int q;

    if (!ler_inteiro(entrada, &q)) {
        erro("nao foi possivel ler Q (numero de consultas) depois das "
             "ligacoes.");
        return 0;
    }
    if (q < 0) {
        erro("Q nao pode ser negativo (foi lido %d).", q);
        return 0;
    }

    printf("\n--- Consultas (Q = %d) ---\n", q);

    for (int j = 0; j < q; j++) {
        int x, y;

        if (!ler_par(entrada, n, "consulta", j + 1, &x, &y))
            return 0;

        printf("Consulta %d: %d e %d estao ligados? %s\n", j + 1, x, y,
               uf_conectados(uf, x, y) ? "SIM" : "NAO");
        if (verboso) /* a busca também comprime caminhos */
            uf_imprime(uf, stdout);
    }
    return 1;
}

static int processar(FILE *entrada, int verboso)
{
    int n, m, ok;
    UnionFind *uf;

    if (!ler_inteiro(entrada, &n) || !ler_inteiro(entrada, &m)) {
        erro("a entrada deve comecar com dois inteiros: N (numero de "
             "elementos) e M (numero de ligacoes).");
        return EXIT_FAILURE;
    }
    if (n < 1) {
        erro("N deve ser pelo menos 1 (foi lido %d).", n);
        return EXIT_FAILURE;
    }
    if (m < 0) {
        erro("M nao pode ser negativo (foi lido %d).", m);
        return EXIT_FAILURE;
    }

    uf = uf_cria(n);
    if (uf == NULL) {
        erro("memoria insuficiente para %d elementos.", n);
        return EXIT_FAILURE;
    }

    printf("Elementos: %d (numerados de 0 a %d)\n", n, n - 1);
    printf("Grupos no inicio: %d\n", uf_num_grupos(uf));
    if (verboso)
        uf_imprime(uf, stdout);

    ok = executar_ligacoes(uf, entrada, n, m, verboso) &&
         executar_consultas(uf, entrada, n, verboso);

    if (ok) {
        printf("\nGrupos ao final: %d\n", uf_num_grupos(uf));
        if (tem_dados_extras(entrada)) {
            fflush(stdout);
            fprintf(stderr, "Aviso: ha dados apos a ultima consulta; foram "
                            "ignorados.\n");
        }
    }

    uf_libera(uf);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}

int main(int argc, char *argv[])
{
    int verboso = 0;
    const char *caminho = NULL;
    FILE *entrada = stdin;
    int status;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0) {
            verboso = 1;
        } else if (strcmp(argv[i], "-h") == 0 ||
                   strcmp(argv[i], "--help") == 0) {
            mostra_uso(argv[0]);
            return EXIT_SUCCESS;
        } else if (argv[i][0] == '-' && argv[i][1] != '\0') {
            fprintf(stderr, "Opcao desconhecida: %s\n", argv[i]);
            mostra_uso(argv[0]);
            return EXIT_FAILURE;
        } else if (caminho == NULL) {
            caminho = argv[i];
        } else {
            fprintf(stderr, "Argumentos demais.\n");
            mostra_uso(argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (caminho != NULL) {
        entrada = fopen(caminho, "r");
        if (entrada == NULL) {
            fprintf(stderr, "Erro: nao foi possivel abrir '%s': %s\n", caminho,
                    strerror(errno));
            return EXIT_FAILURE;
        }
    }

    status = processar(entrada, verboso);

    if (entrada != stdin)
        fclose(entrada);
    return status;
}
