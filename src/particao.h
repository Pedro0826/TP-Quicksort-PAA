#ifndef PARTICAO_H
#define PARTICAO_H

/*
 * Particao de Lomuto com pivo = a[hi] (ultimo elemento do subvetor).
 * Ao final, o pivo fica na posicao retornada; a esquerda ficam os menores
 * e a direita os maiores ou iguais. Usada pelas tres versoes.
 */
int particiona(int *a, int lo, int hi);

#endif
