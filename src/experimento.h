#ifndef EXPERIMENTO_H
#define EXPERIMENTO_H

#define REPETICOES 5

typedef enum { TRADICIONAL = 0, HIBRIDO = 1, HIBRIDO_MED3 = 2 } Versao;
extern const char *NOME_VERSAO[];

typedef struct {
    double ms;       /* tempo medio (ms) */
    double comp;     /* comparacoes medias */
    double troca;    /* trocas/movimentacoes medias */
    int ok;          /* 1 se TODAS as execucoes ordenaram corretamente */
} Resultado;

/*
 * Executa a versao v REPETICOES vezes, sempre sobre uma copia identica de
 * orig[0..n-1], e devolve as medias. Copia e verificacao ficam fora do
 * intervalo cronometrado. m so e usado pelas versoes hibridas.
 */
Resultado executar(Versao v, const int *orig, int n, int m);

#endif
