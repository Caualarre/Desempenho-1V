#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#define N 10000
#define T_MAX 4096
#define BLOCO 16
#define REPETICOES 11
#define SEED 12345


/*
 * Gera o vetor de referência q.
 */
void gerarDados(double *q)
{
    for (int j = 0; j < T_MAX; j++)
    {
        q[j] =
            (double)rand() / RAND_MAX * 100.0;
    }
}


/*
 * Gera um bloco contendo 'quantidade' vetores.
 *
 * Cada vetor possui T_MAX posições.
 */
void gerarBloco(
    double *X,
    int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        for (int j = 0; j < T_MAX; j++)
        {
            X[(size_t)i * T_MAX + j] =
                (double)rand() / RAND_MAX * 100.0;
        }
    }
}


/*
 * Calcula as distâncias dos vetores presentes no bloco.
 *
 * Apenas as primeiras T posições de cada vetor
 * participam do cálculo.
 */
void calcularDistanciasBloco(
    const double *q,
    const double *X,
    double *resultados,
    int T,
    int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        double distancia = 0.0;

        const double *vetor =
            &X[(size_t)i * T_MAX];

        for (int j = 0; j < T; j++)
        {
            double diferenca =
                q[j] - vetor[j];

            distancia +=
                diferenca * diferenca;
        }

        resultados[i] = distancia;
    }
}


/*
 * Comparação para cálculo da mediana.
 */
int compararDoubles(
    const void *a,
    const void *b)
{
    double valorA =
        *(const double *)a;

    double valorB =
        *(const double *)b;

    if (valorA < valorB)
        return -1;

    if (valorA > valorB)
        return 1;

    return 0;
}


/*
 * Calcula a mediana das 11 repetições.
 */
double calcularMediana(double *tempos)
{
    double ordenados[REPETICOES];

    for (int i = 0; i < REPETICOES; i++)
    {
        ordenados[i] = tempos[i];
    }

    qsort(
        ordenados,
        REPETICOES,
        sizeof(double),
        compararDoubles
    );

    return ordenados[REPETICOES / 2];
}


int main(int argc, char *argv[])
{
    /*
     * O programa recebe exatamente um tamanho T.
     *
     * Exemplo:
     *
     * desempenho2.exe 4096
     */

    if (argc != 2)
    {
        fprintf(
            stderr,
            "Uso: %s <T>\n",
            argv[0]
        );

        return 1;
    }


    /*
     * Converte o argumento para inteiro.
     */
    int T = atoi(argv[1]);


    /*
     * Verifica se T é válido.
     */
    if (T <= 0 || T > T_MAX)
    {
        fprintf(
            stderr,
            "Erro: T deve estar entre 1 e %d.\n",
            T_MAX
        );

        return 1;
    }


    /*
     * --------------------------------------------------------
     * SEMENTE
     * --------------------------------------------------------
     *
     * A mesma seed utilizada na versão antiga.
     *
     * Isso garante a mesma sequência de números aleatórios,
     * desde que a ordem de geração seja equivalente.
     */

    srand(SEED);


    /*
     * --------------------------------------------------------
     * FREQUÊNCIA DO CONTADOR
     * --------------------------------------------------------
     */

    LARGE_INTEGER frequencia;

    if (!QueryPerformanceFrequency(&frequencia))
    {
        fprintf(
            stderr,
            "Erro ao obter a frequencia do contador.\n"
        );

        return 1;
    }


    /*
     * --------------------------------------------------------
     * ALOCAÇÃO
     * --------------------------------------------------------
     *
     * q:
     * vetor de referência.
     *
     * X:
     * apenas um bloco de 16 vetores.
     *
     * resultados:
     * resultado das distâncias do bloco.
     */

    double *q = malloc(
        (size_t)T_MAX * sizeof(double)
    );

    double *X = malloc(
        (size_t)BLOCO *
        T_MAX *
        sizeof(double)
    );

    double *resultados = malloc(
        (size_t)BLOCO *
        sizeof(double)
    );


    if (q == NULL ||
        X == NULL ||
        resultados == NULL)
    {
        fprintf(
            stderr,
            "Erro ao alocar memoria.\n"
        );

        free(q);
        free(X);
        free(resultados);

        return 1;
    }


    /*
     * --------------------------------------------------------
     * GERAÇÃO DO VETOR q
     * --------------------------------------------------------
     *
     * A geração ocorre antes da medição.
     */

    gerarDados(q);


    /*
     * --------------------------------------------------------
     * TEMPOS DAS REPETIÇÕES
     * --------------------------------------------------------
     */

    double tempos[REPETICOES] = {0};


    /*
     * --------------------------------------------------------
     * EXPERIMENTO
     * --------------------------------------------------------
     *
     * Para cada bloco:
     *
     * 1. gera os dados uma única vez;
     * 2. executa as 11 repetições sobre os mesmos dados.
     *
     * Assim, a geração não entra na medição e os dados
     * utilizados pelas repetições são exatamente iguais.
     */

    for (int inicio = 0;
         inicio < N;
         inicio += BLOCO)
    {
        int quantidade = N - inicio;

        if (quantidade > BLOCO)
        {
            quantidade = BLOCO;
        }


        /*
         * Gera este bloco apenas uma vez.
         *
         * Não é feito novamente a cada repetição.
         */
        gerarBloco(
            X,
            quantidade
        );


        /*
         * ----------------------------------------------------
         * REPETIÇÕES
         * ----------------------------------------------------
         */

        for (int repeticao = 0;
             repeticao < REPETICOES;
             repeticao++)
        {
            LARGE_INTEGER inicioTempo;
            LARGE_INTEGER fimTempo;


            /*
             * ------------------------------------------------
             * INÍCIO DA REGIÃO CRONOMETRADA
             * ------------------------------------------------
             */

            QueryPerformanceCounter(
                &inicioTempo
            );


            /*
             * Calcula as distâncias.
             */
            calcularDistanciasBloco(
                q,
                X,
                resultados,
                T,
                quantidade
            );


            /*
             * Fim da região cronometrada.
             */
            QueryPerformanceCounter(
                &fimTempo
            );


            /*
             * Acumula o tempo deste bloco
             * na repetição correspondente.
             */
            tempos[repeticao] +=
                (double)(
                    fimTempo.QuadPart -
                    inicioTempo.QuadPart
                )
                /
                (double)frequencia.QuadPart;
        }
    }


    /*
     * --------------------------------------------------------
     * RESULTADO
     * --------------------------------------------------------
     *
     * A mediana representa o tempo utilizado pelo programa.
     */

    double mediana =
        calcularMediana(tempos);


    /*
     * Converte segundos para milissegundos.
     */
    double mediana_ms =
        mediana * 1000.0;


    /*
     * --------------------------------------------------------
     * ÚNICA SAÍDA NO STDOUT
     * --------------------------------------------------------
     *
     * Formato esperado pelo amostragem.py:
     *
     * nome,T,tempo
     */

    printf(
        "caua,%d,%.6f\n",
        T,
        mediana_ms
    );


    /*
     * --------------------------------------------------------
     * LIBERAÇÃO DA MEMÓRIA
     * --------------------------------------------------------
     */

    free(q);
    free(X);
    free(resultados);


    return 0;
}