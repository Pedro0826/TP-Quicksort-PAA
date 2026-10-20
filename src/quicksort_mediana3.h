#ifndef QUICKSORT_MEDIANA3_H
#define QUICKSORT_MEDIANA3_H

/*
 * (c) Quicksort hibrido com mediana de tres, recursivo.
 * Pivo = mediana entre o primeiro, o central e o ultimo elemento do subvetor.
 * Subvetores com MENOS de m elementos sao ordenados por Insertion Sort.
 */
void quicksort_mediana3(int *a, int n, int m);

#endif
