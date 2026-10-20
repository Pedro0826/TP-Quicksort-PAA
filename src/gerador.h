#ifndef GERADOR_H
#define GERADOR_H

typedef enum {
    PERFIL_ALEATORIO = 1,
    PERFIL_ORDENADO,
    PERFIL_INVERSO,
    PERFIL_REPETIDOS,   /* apenas 10 valores distintos */
    PERFIL_PIOR_CASO    /* crescente: com pivo = ultimo, particoes n-1 e 0 */
} Perfil;

extern const char *NOME_PERFIL[];

/* Preenche a[0..n-1] com o perfil pedido. Mesma semente => mesmo vetor. */
void gerar_vetor(Perfil p, int *a, int n, unsigned long long semente);

#endif
