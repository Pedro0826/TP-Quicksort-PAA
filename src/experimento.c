#define _POSIX_C_SOURCE 199309L
#include "experimento.h"
#include "metricas.h"
#include "quicksort_tradicional.h"
#include "quicksort_hibrido.h"
#include "quicksort_mediana3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

const char *NOME_VERSAO[] = {"Tradicional", "Hibrido", "Hibrido+Med3"};

static double agora_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

static int esta_ordenado(const int *a, int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i]) return 0;
    return 1;
}

static long long soma(const int *a, int n) {
    long long s = 0;
    for (int i = 0; i < n; i++) s += a[i];
    return s;
}

static void ordenar(Versao v, int *a, int n, int m) {
    switch (v) {
    case TRADICIONAL:  quicksort_tradicional(a, n);   break;
    case HIBRIDO:      quicksort_hibrido(a, n, m);    break;
    case HIBRIDO_MED3: quicksort_mediana3(a, n, m);   break;
    }
}

Resultado executar(Versao v, const int *orig, int n, int m) {
    Resultado r = {0, 0, 0, 1};
    int *trab = malloc((size_t)n * sizeof(int));
    if (!trab) { fprintf(stderr, "Sem memoria\n"); exit(1); }
    long long soma_original = soma(orig, n);

    for (int k = 0; k < REPETICOES; k++) {
        memcpy(trab, orig, (size_t)n * sizeof(int));   /* fora do tempo */
        metricas_zerar();
        double t0 = agora_ms();
        ordenar(v, trab, n, m);
        double t1 = agora_ms();
        if (!esta_ordenado(trab, n) || soma(trab, n) != soma_original)
            r.ok = 0;                                  /* fora do tempo */
        r.ms    += t1 - t0;
        r.comp  += (double)g_comparacoes;
        r.troca += (double)g_trocas;
    }
    r.ms /= REPETICOES; r.comp /= REPETICOES; r.troca /= REPETICOES;
    free(trab);
    return r;
}
