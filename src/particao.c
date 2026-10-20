#include "particao.h"
#include "metricas.h"

int particiona(int *a, int lo, int hi) {
    int pivo = a[hi], i = lo - 1;
    for (int j = lo; j < hi; j++) {
        g_comparacoes++;
        if (a[j] < pivo) {
            i++;
            if (i != j) troca(a, i, j);
        }
    }
    if (i + 1 != hi) troca(a, i + 1, hi);
    return i + 1;
}
