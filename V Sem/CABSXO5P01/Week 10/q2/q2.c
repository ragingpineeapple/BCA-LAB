#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

#define N 512          
#define MAX_ITER 2000  
#define TOL 1e-6       

void solve_gauss_seidel(double *u, const double *f, double h2, int *out_iters) {
    int iter;
    for (iter = 0; iter < MAX_ITER; iter++) {
        double global_max_diff = 0.0;

        #pragma omp parallel for reduction(max:global_max_diff) schedule(static)
        for (int i = 1; i < N - 1; i++) {
            for (int j = 1; j < N - 1; j++) {
                if ((i + j) % 2 == 0) {
                    int idx = i * N + j;
                    double u_old = u[idx];
                    u[idx] = 0.25 * (u[(i - 1) * N + j] + u[(i + 1) * N + j] +
                                     u[i * N + (j - 1)] + u[i * N + (j + 1)] - h2 * f[idx]);
                    double diff = fabs(u[idx] - u_old);
                    if (diff > global_max_diff) global_max_diff = diff;
                }
            }
        }

        #pragma omp parallel for reduction(max:global_max_diff) schedule(static)
        for (int i = 1; i < N - 1; i++) {
            for (int j = 1; j < N - 1; j++) {
                if ((i + j) % 2 != 0) {
                    int idx = i * N + j;
                    double u_old = u[idx];
                    u[idx] = 0.25 * (u[(i - 1) * N + j] + u[(i + 1) * N + j] +
                                     u[i * N + (j - 1)] + u[i * N + (j + 1)] - h2 * f[idx]);
                    double diff = fabs(u[idx] - u_old);
                    if (diff > global_max_diff) global_max_diff = diff;
                }
            }
        }

        *out_iters = iter + 1;

        if (global_max_diff < TOL) {
            break;
        }
    }
}


void solve_jacobi(double *u_old, double *u_new, const double *f, double h2, int *out_iters) {
    int iter;
    for (iter = 0; iter < MAX_ITER; iter++) {
        double global_max_diff = 0.0;

        #pragma omp parallel for reduction(max:global_max_diff) schedule(static)
        for (int i = 1; i < N - 1; i++) {
            for (int j = 1; j < N - 1; j++) {
                int idx = i * N + j;
                u_new[idx] = 0.25 * (u_old[(i - 1) * N + j] + u_old[(i + 1) * N + j] +
                                     u_old[i * N + (j - 1)] + u_old[i * N + (j + 1)] - h2 * f[idx]);
                double diff = fabs(u_new[idx] - u_old[idx]);
                if (diff > global_max_diff) global_max_diff = diff;
            }
        }

        #pragma omp parallel for schedule(static)
        for (int i = 1; i < N - 1; i++) {
            for (int j = 1; j < N - 1; j++) {
                int idx = i * N + j;
                u_old[idx] = u_new[idx];
            }
        }

        *out_iters = iter + 1;

        if (global_max_diff < TOL) {
            break;
        }
    }
}

int main() {
    size_t num_elements = (size_t)N * N;
    
    double *u_gs = (double *)calloc(num_elements, sizeof(double));
    double *u_jacobi_old = (double *)calloc(num_elements, sizeof(double));
    double *u_jacobi_new = (double *)calloc(num_elements, sizeof(double));
    double *f = (double *)calloc(num_elements, sizeof(double));

    f[(N / 2) * N + (N / 2)] = 100.0;

    double h = 1.0 / (N - 1);
    double h2 = h * h;

    int gs_iters = MAX_ITER;
    int jacobi_iters = MAX_ITER;

    printf("====================================================\n");
    printf("Comparing Solvers on %dx%d Grid (OpenMP Threads: %d)\n", N, N, omp_get_max_threads());
    printf("====================================================\n\n");

    double start_gs = omp_get_wtime();
    solve_gauss_seidel(u_gs, f, h2, &gs_iters);
    double end_gs = omp_get_wtime();
    double time_gs = end_gs - start_gs;

    printf("1. Red-Black Gauss-Seidel Method:\n");
    printf("   - Time Taken : %.4f seconds\n", time_gs);
    printf("   - Iterations : %d\n\n", gs_iters);

    double start_jacobi = omp_get_wtime();
    solve_jacobi(u_jacobi_old, u_jacobi_new, f, h2, &jacobi_iters);
    double end_jacobi = omp_get_wtime();
    double time_jacobi = end_jacobi - start_jacobi;

    printf("2. Jacobi Method:\n");
    printf("   - Time Taken : %.4f seconds\n", time_jacobi);
    printf("   - Iterations : %d\n\n", jacobi_iters);

    printf("----------------------------------------------------\n");
    printf("Speedup Ratio (Time) : %.2fx faster with Gauss-Seidel\n", time_jacobi / time_gs);
    printf("Iteration Ratio      : ~%.2fx fewer iterations needed\n", (double)jacobi_iters / gs_iters);
    printf("----------------------------------------------------\n");

    free(u_gs);
    free(u_jacobi_old);
    free(u_jacobi_new);
    free(f);

    return 0;
}
