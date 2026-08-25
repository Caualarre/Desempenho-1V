# Trabalho 1 — Distância entre Vetores

Implementação em C do cálculo da distância quadrática entre um vetor de referência e um conjunto de vetores, acompanhada de experimentos para avaliar o comportamento da implementação para diferentes tamanhos de vetor.

## 1. Objetivo

O objetivo deste trabalho é implementar o cálculo da distância quadrática entre um vetor de referência `q` e `N` vetores pertencentes ao conjunto `X`.

Para cada vetor `xi`, é calculada a distância:

D(q, xi) = Σ(qj - xij)²

Os resultados são armazenados para todos os `N` vetores.

Além da implementação, são realizados experimentos para analisar o comportamento do tempo de execução conforme o tamanho `T` dos vetores é alterado.

## 2. Linguagem e ferramentas

- Linguagem: C
- Compilador: GCC
- Editor: Visual Studio Code 1.134
- Sistema operacional: Windows 11
- Contador de tempo: `QueryPerformanceCounter`
- Número de repetições por tamanho de vetor: 11

## 3. Configuração do experimento

O número de vetores `N` é mantido constante em todos os experimentos:

N = 10000

São avaliados os seguintes tamanhos `T`:

T ∈ {32, 64, 128, 256, 512, 1024, 2048, 4096}

Para cada valor de `T`, o cálculo é executado 11 vezes.

## 4. Geração dos dados

Os dados utilizados nos experimentos são gerados pelo próprio programa.

Os valores são gerados no intervalo:

[0, 100]

Uma semente fixa é utilizada na geração dos números pseudoaleatórios, garantindo que os mesmos dados sejam utilizados em diferentes execuções do programa.

O vetor `q`, o conjunto `X` e o espaço destinado aos resultados são alocados e inicializados antes da região de código utilizada para a coleta dos tempos.

Os dados não são novamente alocados ou inicializados durante a região cronometrada.

## 5. Medição do tempo

A medição considera exclusivamente o cálculo das distâncias.

A região medida inicia imediatamente antes do cálculo das distâncias e termina imediatamente após o armazenamento dos resultados.

A alocação de memória, geração e inicialização dos dados, operações de arquivo e apresentação dos resultados não fazem parte da região cronometrada.

No Windows, é utilizado o contador de alta resolução `QueryPerformanceCounter`, juntamente com `QueryPerformanceFrequency`.

## 6. Índices de desempenho

Além do tempo de execução, são calculados dois índices de desempenho.

### Vetores processados por segundo

Pv = N / t

Representa a quantidade de vetores processados por segundo.

### Elementos processados por segundo

Pe = (N × T) / t

Representa a quantidade de elementos processados por segundo.

Para os índices de desempenho, é utilizada a mediana dos 11 tempos obtidos para cada tamanho `T`.

## 7. Arquivos de resultados

### `resultados.csv`

Contém as medições individuais realizadas durante os experimentos.

Cada registro apresenta:

- tamanho `T`;
- número da repetição;
- tempo de execução em segundos.

### `resumo.csv`

Contém as estatísticas calculadas para cada tamanho `T`:

- média;
- mediana;
- mínimo;
- máximo;
- desvio padrão;
- `Pv`;
- `Pe`.

## 8. Compilação e Execução

Com o GCC instalado e disponível no terminal, execute:

```bash
gcc desempenho-c.c -o desempenho-c.exe

.\desempenho-c.exe
```
