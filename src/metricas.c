#include "metricas.h"

unsigned long long g_comparacoes = 0;
unsigned long long g_trocas = 0;

void metricas_zerar(void) {
    g_comparacoes = 0;
    g_trocas = 0;
}
