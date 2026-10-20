#include "quicksort_tradicional.h"
#include "particao.h"

static void qs(int *a, int lo, int hi) {
    if (lo >= hi) return;
    int p = particiona(a, lo, hi);
    qs(a, lo, p - 1);
    qs(a, p + 1, hi);
}

void quicksort_tradicional(int *a, int n) {
    qs(a, 0, n - 1);
}
