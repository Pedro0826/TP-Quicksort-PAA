#ifndef QUICKSORT_HIBRIDO_H
#define QUICKSORT_HIBRIDO_H

/*
 * (b) Quicksort hibrido, recursivo.
 * Mesma politica de pivo do tradicional (ultimo elemento). Subvetores com
 * MENOS de m elementos sao ordenados por Insertion Sort.
 */
void quicksort_hibrido(int *a, int n, int m);

#endif
