#ifndef METRICAS_H
#define METRICAS_H

/*
 * Contadores globais de operacoes (iguais para todas as versoes):
 *   comparacoes : toda comparacao entre DOIS elementos do vetor.
 *   trocas      : cada troca de dois elementos (1) + cada deslocamento
 *                 a[j+1] = a[j] do Insertion Sort (1).
 */
extern unsigned long long g_comparacoes;
extern unsigned long long g_trocas;

void metricas_zerar(void);

/* Troca a[i] e a[j] e contabiliza 1 troca. */
static inline void troca(int *a, int i, int j) {
    int t = a[i]; a[i] = a[j]; a[j] = t;
    g_trocas++;
}

#endif
