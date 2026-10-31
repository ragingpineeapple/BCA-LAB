#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 512          
#define MAX_ITER 1000  

int main() {
    int i, j, iter;

    double **u = (double **)malloc(N * sizeof(double *));
    for (i = 0; i < N; i++) {
        u[i] = (double *)calloc(N, sizeof(double));
    }

    printf("Starting Red-Black Gauss-Seidel with %d iterations on a %dx%d grid...\n", MAX_ITER, N, N);


    double start_time = omp_get_wtime();

    for (iter = 0; iter < MAX_ITER; iter++) {
        
        #pragma omp parallel for private(j) schedule(static)
        for (i = 1; i < N - 1; i++) {
            int start_j = (i % 2 == 0) ? 1 : 2;
            for (j = start_j; j < N - 1; j += 2) {
                u[i][j] = 0.25 * (u[i+1][j] + u[i-1][j] + u[i][j+1] + u[i][j-1]);
            }
        }

        #pragma omp parallel for private(j) schedule(static)
        for (i = 1; i < N - 1; i++) {
            int start_j = (i % 2 == 0) ? 2 : 1;
            for (j = start_j; j < N - 1; j += 2) {
                u[i][j] = 0.25 * (u[i+1][j] + u[i-1][j] + u[i][j+1] + u[i][j-1]);
            }
        }
    }

    double end_time = omp_get_wtime();

    printf("Finished! Execution Time: %f seconds\n", end_time - start_time);

    for (i = 0; i < N; i++) {
        free(u[i]);
    }
    free(u);

    return 0;
}