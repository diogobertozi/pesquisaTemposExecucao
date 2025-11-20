#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>   // memset
#include <cblas.h>

#define REPS 5  // número de repetições para tirar média

double elapsed_sec(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) +
           (end.tv_nsec - start.tv_nsec) / 1e9;
}

int main(void) {
    int dimensoes[] = {200, 500, 1000, 1500, 2000};
    int num_dim = sizeof(dimensoes) / sizeof(dimensoes[0]);

    srand((unsigned int)time(NULL));

    for (int d = 0; d < num_dim; d++) {
        int n = dimensoes[d];
        size_t tamanho = (size_t)n * (size_t)n;

        double *A = (double *)malloc(tamanho * sizeof(double));
        double *B = (double *)malloc(tamanho * sizeof(double));
        double *S = (double *)malloc(tamanho * sizeof(double)); // soma
        double *C = (double *)malloc(tamanho * sizeof(double)); // produto

        if (!A || !B || !S || !C) {
            fprintf(stderr, "Falha ao alocar memoria para n = %d\n", n);
            return 1;
        }

        // Preenche A e B com valores aleatórios
        for (size_t i = 0; i < tamanho; i++) {
            A[i] = (double)(rand() % 9 + 1);
            B[i] = (double)(rand() % 9 + 1);
        }

        printf("\n=== MATRIZES %dx%d (OpenBLAS) ===\n", n, n);

        // Soma A + B
        for (size_t i = 0; i < tamanho; i++) {
            S[i] = A[i] + B[i];
        }
        printf("Soma concluída.\n");

        // Benchmark da multiplicação C = A x B com BLAS
        double soma_tempos = 0.0;

        for (int r = 0; r < REPS; r++) {
            memset(C, 0, tamanho * sizeof(double));

            struct timespec inicio, fim;
            clock_gettime(CLOCK_MONOTONIC, &inicio);

            cblas_dgemm(
                CblasRowMajor, CblasNoTrans, CblasNoTrans,
                n,   // M
                n,   // N
                n,   // K
                1.0, // alpha
                A, n,
                B, n,
                0.0, // beta
                C, n
            );

            clock_gettime(CLOCK_MONOTONIC, &fim);
            double dt = elapsed_sec(inicio, fim);
            soma_tempos += dt;
        }

        double tempo_medio = soma_tempos / REPS;
        printf("Multiplicacao BLAS concluida. Tempo medio (%d reps): %.6f segundos.\n",
               REPS, tempo_medio);

        free(A);
        free(B);
        free(S);
        free(C);
    }

    return 0;
}