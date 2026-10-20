/*
 * Estudo comparativo de versoes do Quicksort - menu principal.
 * Os algoritmos ficam em quicksort_*.c; aqui so ha interface e orquestracao.
 */
#include <stdio.h>
#include <stdlib.h>
#include "experimento.h"
#include "gerador.h"

#define SEMENTE_TESTE 12345ULL
#define SEMENTE_CALIB 987654321ULL

static int g_m = 20;   /* valor de M em uso */

/* ------------------------------------------------------------------ UI */
static int ler_int(const char *msg, int min, int max) {
    char buf[64];
    for (;;) {
        printf("%s", msg);
        if (!fgets(buf, sizeof buf, stdin)) exit(0);
        char *fim;
        long x = strtol(buf, &fim, 10);
        if (fim != buf && x >= min && x <= max) return (int)x;
        printf("  Valor invalido (%d a %d).\n", min, max);
    }
}

static Perfil ler_perfil(void) {
    printf("\nPerfil da entrada:\n"
           "  1) Aleatorio\n  2) Ordenado\n  3) Inverso\n"
           "  4) Muitos repetidos (10 valores distintos)\n"
           "  5) Pior caso do tradicional (crescente; pivo = ultimo = maior)\n");
    return (Perfil)ler_int("Perfil: ", 1, 5);
}

static void cabecalho(void) {
    printf("\n%-14s %12s %16s %16s %s\n", "Versao", "Tempo(ms)",
           "Comparacoes", "Trocas/mov.", "Ordenado?");
}

static void linha(Versao v, Resultado r) {
    printf("%-14s %12.4f %16.0f %16.0f %s\n", NOME_VERSAO[v], r.ms, r.comp,
           r.troca, r.ok ? "OK" : "FALHA");
}

/* ---------------------------------------------------------------- opcoes */
static void rodar(const Versao *versoes, int qtd) {
    Perfil p = ler_perfil();
    int n = ler_int("Tamanho n (ex.: 1000, 5000, 10000, 50000): ", 2, 5000000);
    int *a = malloc((size_t)n * sizeof(int));
    gerar_vetor(p, a, n, SEMENTE_TESTE);   /* mesmo vetor para todas as versoes */
    printf("\n%s | n=%d | M=%d | media de %d execucoes\n", NOME_PERFIL[p], n,
           g_m, REPETICOES);
    cabecalho();
    for (int i = 0; i < qtd; i++) linha(versoes[i], executar(versoes[i], a, n, g_m));
    free(a);
}

/* Calibra M com entradas ALEATORIAS de tamanhos/semente diferentes dos testes finais. */
static void calibrar(void) {
    static const int Ms[] = {5, 10, 20, 30, 50};
    static const int tams[] = {20000, 100000, 300000};
    double tot[2][5] = {{0}};

    printf("\nCalibracao de M (entradas aleatorias, semente propria, %d execucoes)\n",
           REPETICOES);
    printf("%-6s", "M");
    for (int t = 0; t < 3; t++) printf(" Hib n=%-7d", tams[t]);
    printf(" | soma Hib | soma H+Med3\n");
    for (int m = 0; m < 5; m++) {
        printf("%-6d", Ms[m]);
        for (int t = 0; t < 3; t++) {
            int n = tams[t];
            int *a = malloc((size_t)n * sizeof(int));
            gerar_vetor(PERFIL_ALEATORIO, a, n, SEMENTE_CALIB + (unsigned)n);
            Resultado h  = executar(HIBRIDO, a, n, Ms[m]);
            Resultado h3 = executar(HIBRIDO_MED3, a, n, Ms[m]);
            tot[0][m] += h.ms;
            tot[1][m] += h3.ms;
            printf(" %14.3f", h.ms);
            free(a);
        }
        printf(" | %8.3f | %8.3f\n", tot[0][m], tot[1][m]);
    }
    int melhor = 0;
    for (int m = 1; m < 5; m++) if (tot[0][m] < tot[0][melhor]) melhor = m;
    printf("\nMelhor M (menor soma de tempos do Hibrido): %d\n", Ms[melhor]);
    if (ler_int("Adotar este valor? (1=sim, 0=nao): ", 0, 1)) g_m = Ms[melhor];
    printf("M em uso: %d\n", g_m);
}

/* Todas as combinacoes -> tela + resultados.csv (para tabelas e graficos). */
static void bateria_completa(void) {
    static const int tams[] = {1000, 5000, 10000, 50000};
    FILE *f = fopen("resultados.csv", "w");
    if (!f) { perror("resultados.csv"); return; }
    fprintf(f, "perfil,n,versao,M,tempo_ms,comparacoes,trocas,ordenado\n");
    for (int p = PERFIL_ALEATORIO; p <= PERFIL_PIOR_CASO; p++) {
        for (int t = 0; t < 4; t++) {
            int n = tams[t];
            int *a = malloc((size_t)n * sizeof(int));
            gerar_vetor((Perfil)p, a, n, SEMENTE_TESTE);
            printf("\n%s | n=%d | M=%d\n", NOME_PERFIL[p], n, g_m);
            cabecalho();
            for (int v = 0; v < 3; v++) {
                Resultado r = executar((Versao)v, a, n, g_m);
                linha((Versao)v, r);
                fprintf(f, "%s,%d,%s,%d,%.6f,%.0f,%.0f,%d\n", NOME_PERFIL[p], n,
                        NOME_VERSAO[v], g_m, r.ms, r.comp, r.troca, r.ok);
                fflush(f);
            }
            free(a);
        }
    }
    fclose(f);
    printf("\nResultados gravados em resultados.csv\n");
}

int main(void) {
    static const Versao todas[] = {TRADICIONAL, HIBRIDO, HIBRIDO_MED3};
    for (;;) {
        printf("\n===== QUICKSORT - ESTUDO COMPARATIVO =====  (M atual = %d)\n"
               " 1) Quicksort tradicional\n"
               " 2) Quicksort hibrido\n"
               " 3) Quicksort hibrido + mediana de tres\n"
               " 4) Comparar as tres versoes (mesma entrada)\n"
               " 5) Calibrar M\n"
               " 6) Definir M manualmente\n"
               " 7) Bateria completa (gera resultados.csv)\n"
               " 0) Sair\n", g_m);
        switch (ler_int("Opcao: ", 0, 7)) {
        case 1: rodar(&todas[0], 1); break;
        case 2: rodar(&todas[1], 1); break;
        case 3: rodar(&todas[2], 1); break;
        case 4: rodar(todas, 3);     break;
        case 5: calibrar();          break;
        case 6: g_m = ler_int("Novo M (2 a 1000): ", 2, 1000); break;
        case 7: bateria_completa();  break;
        case 0: return 0;
        }
    }
}
