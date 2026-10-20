#include "insertion_sort.h"
#include "metricas.h"

void insertion_sort(int *a, int lo, int hi) {
    for (int i = lo + 1; i <= hi; i++) {
        int chave = a[i], j = i - 1;
        while (j >= lo) {
            g_comparacoes++;
            if (a[j] > chave) {
                a[j + 1] = a[j];
                g_trocas++;          /* um deslocamento = 1 movimentacao */
                j--;
            } else {
                break;
            }
        }
        a[j + 1] = chave;
    }
}
