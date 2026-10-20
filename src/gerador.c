#include "gerador.h"

const char *NOME_PERFIL[] = {"", "Aleatorio", "Ordenado", "Inverso",
                             "Repetidos", "Pior caso"};

/* xorshift64: gera a mesma sequencia em qualquer maquina/compilador. */
static unsigned long long estado;
static unsigned long long proximo(void) {
    estado ^= estado << 13;
    estado ^= estado >> 7;
    estado ^= estado << 17;
    return estado;
}

void gerar_vetor(Perfil p, int *a, int n, unsigned long long semente) {
    estado = semente ? semente : 88172645463325252ULL;
    for (int i = 0; i < n; i++) {
        switch (p) {
        case PERFIL_ALEATORIO: a[i] = (int)(proximo() % 1000000); break;
        case PERFIL_ORDENADO:  a[i] = i;     break;
        case PERFIL_INVERSO:   a[i] = n - i; break;
        case PERFIL_REPETIDOS: a[i] = (int)(proximo() % 10); break;
        case PERFIL_PIOR_CASO: a[i] = i;     break;
        }
    }
}
