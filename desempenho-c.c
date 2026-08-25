#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

#define N 10000
#define T_MAX 4096
#define REPETICOES 11

void gerarDados(double *q, double *X)
{
    // Gera os valores do vetor de referência q
    for (int j = 0; j < T_MAX; j++)
    {
        q[j] = (double)rand() / RAND_MAX * 100.0;
    }

    // Gera todos os valores de X
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < T_MAX; j++)
        {
            X[i * T_MAX + j] =
                (double)rand() / RAND_MAX * 100.0;
        }
    }
}

void calcularDistancias(
    double *q,
    double *X,
    double *resultados,
    int T)
{
    for (int i = 0; i < N; i++)
    {
        double distancia = 0.0;

        for (int j = 0; j < T; j++)
        {
            double diferenca =
                q[j] - X[i * T_MAX + j];

            distancia += diferenca * diferenca;
        }

        resultados[i] = distancia;
    }
}

int compararDoubles(const void *a, const void *b)
{
    double valorA = *(const double *)a;
    double valorB = *(const double *)b;

    if (valorA < valorB)
        return -1;

    if (valorA > valorB)
        return 1;

    return 0;
}

double calcularMedia(double *tempos)
{
    double soma = 0.0;

    for (int i = 0; i < REPETICOES; i++)
    {
        soma += tempos[i];
    }

    return soma / REPETICOES;
}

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

double calcularMinimo(double *tempos)
{
    double minimo = tempos[0];

    for (int i = 1; i < REPETICOES; i++)
    {
        if (tempos[i] < minimo)
        {
            minimo = tempos[i];
        }
    }

    return minimo;
}

double calcularMaximo(double *tempos)
{
    double maximo = tempos[0];

    for (int i = 1; i < REPETICOES; i++)
    {
        if (tempos[i] > maximo)
        {
            maximo = tempos[i];
        }
    }

    return maximo;
}

double calcularDesvioPadrao(
    double *tempos,
    double media)
{
    double soma = 0.0;

    for (int i = 0; i < REPETICOES; i++)
    {
        double diferenca =
            tempos[i] - media;

        soma += diferenca * diferenca;
    }

    // Desvio padrão amostral
    double variancia =
        soma / (REPETICOES - 1);

    return sqrt(variancia);
}

int main(void)
{
    /*
     * Semente fixa.
     *
     * Isso garante que os dados gerados
     * sejam sempre os mesmos entre execuções.
     */
    srand(12345);

    int tamanhosT[] = {
        32,
        64,
        128,
        256,
        512,
        1024,
        2048,
        4096
    };

    int quantidadeT =
        sizeof(tamanhosT) / sizeof(tamanhosT[0]);

    /*
     * Obtém a frequência do contador
     * de alta resolução.
     */
    LARGE_INTEGER frequencia;

    if (!QueryPerformanceFrequency(&frequencia))
    {
        printf(
            "Erro ao obter a frequencia do contador.\n"
        );

        return 1;
    }

    /*
     * ALLOCAÇÃO DE MEMÓRIA
     */

    double *q = malloc(
        T_MAX * sizeof(double)
    );

    double *X = malloc(
        (size_t)N * T_MAX * sizeof(double)
    );

    double *resultados = malloc(
        N * sizeof(double)
    );

    if (q == NULL ||
        X == NULL ||
        resultados == NULL)
    {
        printf("Erro ao alocar memoria.\n");

        free(q);
        free(X);
        free(resultados);

        return 1;
    }

    /*
     * GERAÇÃO DOS DADOS
     *
     * Os dados são gerados uma única vez e
     * utilizados em todos os experimentos.
     */
    gerarDados(q, X);

    /*
     * ABERTURA DOS ARQUIVOS
     */

    FILE *arquivoResultados =
        fopen("resultados.csv", "w");

    FILE *arquivoResumo =
        fopen("resumo.csv", "w");

    if (arquivoResultados == NULL ||
        arquivoResumo == NULL)
    {
        printf(
            "Erro ao criar os arquivos CSV.\n"
        );

        if (arquivoResultados != NULL)
            fclose(arquivoResultados);

        if (arquivoResumo != NULL)
            fclose(arquivoResumo);

        free(q);
        free(X);
        free(resultados);

        return 1;
    }

    /*
     * CABEÇALHOS DOS CSVs
     */

    fprintf(
        arquivoResultados,
        "T,repeticao,tempo_segundos\n"
    );

    fprintf(
        arquivoResumo,
        "T,media,mediana,minimo,maximo,"
        "desvio_padrao,Pv,Pe\n"
    );

    /*
     * INFORMAÇÕES DO EXPERIMENTO
     */

    printf("========================================\n");
    printf("CONFIGURACAO DO EXPERIMENTO\n");
    printf("========================================\n");

    printf("N = %d\n", N);
    printf("T_MAX = %d\n", T_MAX);
    printf(
        "Repeticoes por T = %d\n",
        REPETICOES
    );

    printf(
        "Frequencia do contador = %lld Hz\n",
        frequencia.QuadPart
    );

    printf("\nDados gerados com sucesso.\n");

    /*
     * EXPERIMENTOS
     */

    for (int experimento = 0;
         experimento < quantidadeT;
         experimento++)
    {
        int T = tamanhosT[experimento];

        double tempos[REPETICOES];

        printf("\n");
        printf("========================================\n");
        printf(
            "T = %d | N = %d\n",
            T,
            N
        );
        printf("========================================\n");

        /*
         * REPETIÇÕES
         */

        for (int repeticao = 0;
             repeticao < REPETICOES;
             repeticao++)
        {
            LARGE_INTEGER inicio;
            LARGE_INTEGER fim;

            /*
             * INÍCIO DA REGIÃO MEDIDA
             */

            QueryPerformanceCounter(&inicio);

            calcularDistancias(
                q,
                X,
                resultados,
                T
            );

            QueryPerformanceCounter(&fim);

            /*
             * FIM DA REGIÃO MEDIDA
             */

            tempos[repeticao] =
                (double)(
                    fim.QuadPart -
                    inicio.QuadPart
                )
                /
                (double)frequencia.QuadPart;

            /*
             * Guarda a medição no vetor
             */
            printf(
                "Repeticao %2d: %.9f segundos\n",
                repeticao + 1,
                tempos[repeticao]
            );

            /*
             * Guarda a medição no CSV
             */
            fprintf(
                arquivoResultados,
                "%d,%d,%.9f\n",
                T,
                repeticao + 1,
                tempos[repeticao]
            );
        }

        /*
         * ESTATÍSTICAS
         */

        double media =
            calcularMedia(tempos);

        double mediana =
            calcularMediana(tempos);

        double minimo =
            calcularMinimo(tempos);

        double maximo =
            calcularMaximo(tempos);

        double desvioPadrao =
            calcularDesvioPadrao(
                tempos,
                media
            );

        /*
         * ÍNDICES DE DESEMPENHO
         *
         * A mediana é utilizada como
         * tempo representativo.
         */

        double Pv =
            (double)N / mediana;

        double Pe =
            ((double)N * T) / mediana;

        /*
         * Exibição no terminal
         */

        printf("\n");
        printf("Estatisticas:\n");

        printf(
            "Media:          %.9f s\n",
            media
        );

        printf(
            "Mediana:        %.9f s\n",
            mediana
        );

        printf(
            "Minimo:         %.9f s\n",
            minimo
        );

        printf(
            "Maximo:         %.9f s\n",
            maximo
        );

        printf(
            "Desvio padrao:  %.9f s\n",
            desvioPadrao
        );

        printf("\n");

        printf(
            "Pv: %.2f vetores/s\n",
            Pv
        );

        printf(
            "Pe: %.2f elementos/s\n",
            Pe
        );

        /*
         * Guarda o resumo no CSV
         */

        fprintf(
            arquivoResumo,
            "%d,%.9f,%.9f,%.9f,%.9f,"
            "%.9f,%.2f,%.2f\n",
            T,
            media,
            mediana,
            minimo,
            maximo,
            desvioPadrao,
            Pv,
            Pe
        );
    }

    /*
     * FECHAMENTO DOS ARQUIVOS
     */

    fclose(arquivoResultados);
    fclose(arquivoResumo);

    /*
     * LIBERAÇÃO DA MEMÓRIA
     */

    free(q);
    free(X);
    free(resultados);

    printf("\n========================================\n");
    printf("EXPERIMENTOS FINALIZADOS\n");
    printf("========================================\n");

    printf("Arquivo gerado: resultados.csv\n");
    printf("Arquivo gerado: resumo.csv\n");

    return 0;
}