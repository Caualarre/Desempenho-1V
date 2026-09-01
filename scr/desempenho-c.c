#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define N 10000
#define VALOR_MIN 0.0
#define VALOR_MAX 100.0
#define SEED 12345

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        return 1;
    }

    int T = atoi(argv[1]);

    if (T <= 0)
    {
        return 1;
    }

    /* ========================================================
       Alocação
       ======================================================== */

    double *q = malloc(T * sizeof(double));
    double *X = malloc((size_t)N * T * sizeof(double));
    double *resultados = malloc(N * sizeof(double));

    if (q == NULL || X == NULL || resultados == NULL)
    {
        free(q);
        free(X);
        free(resultados);
        return 1;
    }

    /* ========================================================
       Geração dos dados
       ======================================================== */

    srand(SEED);

    for (int j = 0; j < T; j++)
    {
        q[j] = VALOR_MIN +
               ((double)rand() / RAND_MAX) *
               (VALOR_MAX - VALOR_MIN);
    }

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < T; j++)
        {
            X[(size_t)i * T + j] =
                VALOR_MIN +
                ((double)rand() / RAND_MAX) *
                (VALOR_MAX - VALOR_MIN);
        }
    }

    /* ========================================================
       Cronometria
       ======================================================== */

    LARGE_INTEGER inicio;
    LARGE_INTEGER fim;
    LARGE_INTEGER frequencia;

    QueryPerformanceFrequency(&frequencia);

    QueryPerformanceCounter(&inicio);

    /* ========================================================
       Região cronometrada
       ======================================================== */

    for (int i = 0; i < N; i++)
    {
        double soma = 0.0;

        for (int j = 0; j < T; j++)
        {
            double diferenca =
                q[j] - X[(size_t)i * T + j];

            soma += diferenca * diferenca;
        }

        resultados[i] = soma;
    }

    /* ========================================================
       Fim da região cronometrada
       ======================================================== */

    QueryPerformanceCounter(&fim);

    double tempo_segundos =
        (double)(fim.QuadPart - inicio.QuadPart) /
        (double)frequencia.QuadPart;

    double tempo_milissegundos =
        tempo_segundos * 1000.0;

    /* ========================================================
       ÚNICA saída do programa
       ======================================================== */

    printf("caua,%d,%.6f\n", T, tempo_milissegundos);

    /* ========================================================
       Liberação da memória
       ======================================================== */

    free(q);
    free(X);
    free(resultados);

    return 0;
}