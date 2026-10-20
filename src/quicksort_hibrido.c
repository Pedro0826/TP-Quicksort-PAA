#include "quicksort_hibrido.h"
#include "particao.h"
#include "insertion_sort.h"

static void qs(int *a, int lo, int hi, int m) {
    if (lo >= hi) return;
    if (hi - lo + 1 < m) {            /* subvetor pequeno: Insertion Sort */
        insertion_sort(a, lo, hi);
        return;
    }
    int p = particiona(a, lo, hi);
    qs(a, lo, p - 1, m);
    qs(a, p + 1, hi, m);
}

void quicksort_hibrido(int *a, int n, int m) {
    qs(a, 0, n - 1, m);
}
