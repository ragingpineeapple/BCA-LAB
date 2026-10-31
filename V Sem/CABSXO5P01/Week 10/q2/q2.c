#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 512          
#define MAX_ITER 1000  

double** allocate_grid(int n) {
    double **u = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        u[i] = (double *)calloc(n, sizeof(double));
    }
    return u;
}

void free_grid(double **u, int n) {
    for (int i = 0; i < n; i++) {
        free(u[i]);
    }
    free(u);
}

void copy_grid(double **src, double **dest, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

void run_red_black_gs(double **u, int n, int max_iter) {
    int i, j, iter;
    for (iter = 0; iter < max_iter; iter++) {
        #pragma omp parallel for private(j) schedule(static)
        for (i = 1; i < n - 1; i++) {
            int start_j = (i % 2 == 0) ? 1 : 2;
            for (j = start_j; j < n - 1; j += 2) {
                u[i][j] = 0.25 * (u[i+1][j] + u[i-1][j] + u[i][j+1] + u[i][j-1]);
            }
        }

        #pragma omp parallel for private(j) schedule(static)
        for (i = 1; i < n - 1; i++) {
            int start_j = (i % 2 == 0) ? 2 : 1;
            for (j = start_j; j < n - 1; j += 2) {
                u[i][j] = 0.25 * (u[i+1][j] + u[i-1][j] + u[i][j+1] + u[i][j-1]);
            }
        }
    }
}

void run_jacobi(double ***u_ptr, double ***u_new_ptr, int n, int max_iter) {
    double **u = *u_ptr;
    double **u_new = *u_new_ptr;
    int i, j, iter;

    for (iter = 0; iter < max_iter; iter++) {
        #pragma omp parallel for private(j) schedule(static)
        for (i = 1; i < n - 1; i++) {
            for (j = 1; j < n - 1; j++) {
                u_new[i][j] = 0.25 * (u[i+1][j] + u[i-1][j] + u[i][j+1] + u[i][j-1]);
            }
        }
        double **temp = u;
        u = u_new;
        u_new = temp;
    }
    *u_ptr = u;
    *u_new_ptr = u_new;
}

int main() {
    printf("Initializing grids of size %dx%d for %d iterations...\n\n", N, N, MAX_ITER);

    double **u_gs = allocate_grid(N);
    double **u_jacobi_base = allocate_grid(N);
    double **u_jacobi_new = allocate_grid(N);

    u_gs[N/2][N/2] = 100.0;
    u_jacobi_base[N/2][N/2] = 100.0;

    printf("Running Red-Black Gauss-Seidel...\n");
    double start_time_gs = omp_get_wtime();
    
    run_red_black_gs(u_gs, N, MAX_ITER);
    
    double end_time_gs = omp_get_wtime();
    double time_gs = end_time_gs - start_time_gs;
    printf("Red-Black Gauss-Seidel Time: %f seconds\n\n", time_gs);

    printf("Running Jacobi Method...\n");
    double start_time_jacobi = omp_get_wtime();
    
    run_jacobi(&u_jacobi_base, &u_jacobi_new, N, MAX_ITER);
    
    double end_time_jacobi = omp_get_wtime();
    double time_jacobi = end_time_jacobi - start_time_jacobi;
    printf("Jacobi Method Time:          %f seconds\n\n", time_jacobi);

    printf("==========================================\n");
    printf("           PERFORMANCE COMPARISON         \n");
    printf("==========================================\n");
    printf("Grid Size:        %dx%d\n", N, N);
    printf("Iterations:       %d\n", MAX_ITER);
    printf("GS Time:          %f s\n", time_gs);
    printf("Jacobi Time:      %f s\n", time_jacobi);
    if (time_gs < time_jacobi) {
        printf("Red-Black GS is %.2fx faster than Jacobi.\n", time_jacobi / time_gs);
    } else {
        printf("Jacobi is %.2fx faster than Red-Black GS.\n", time_gs / time_jacobi);
    }
    printf("==========================================\n");

    // Clean up memory
    free_grid(u_gs, N);
    free_grid(u_jacobi_base, N);
    free_grid(u_jacobi_new, N);

    return 0;
}