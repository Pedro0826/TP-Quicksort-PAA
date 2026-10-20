#include "quicksort_mediana3.h"
#include "particao.h"
#include "insertion_sort.h"
#include "metricas.h"

/* Coloca a mediana de a[lo], a[meio], a[hi] em a[hi], onde a particao
 * de Lomuto espera encontrar o pivo. */
static void mediana_de_tres(int *a, int lo, int hi) {
    int meio = lo + (hi - lo) / 2;
    g_comparacoes++; if (a[meio] < a[lo])   troca(a, meio, lo);
    g_comparacoes++; if (a[hi]   < a[lo])   troca(a, hi, lo);
    g_comparacoes++; if (a[hi]   < a[meio]) troca(a, hi, meio);
    /* agora a[lo] <= a[meio] <= a[hi]: a mediana esta em a[meio] */
    troca(a, meio, hi);
}

static void qs(int *a, int lo, int hi, int m) {
    if (lo >= hi) return;
    if (hi - lo + 1 < m) {
        insertion_sort(a, lo, hi);
        return;
    }
    mediana_de_tres(a, lo, hi);
    int p = particiona(a, lo, hi);
    qs(a, lo, p - 1, m);
    qs(a, p + 1, hi, m);
}

void quicksort_mediana3(int *a, int n, int m) {
    qs(a, 0, n - 1, m);
}
