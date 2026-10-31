#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 4

int main(int argc, char** argv) {
    int rank, size;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);


    if (N % size != 0) {
        if (rank == 0) {
            printf("Error: N (%d) must be divisible by the number of processes (%d).\n", N, size);
        }
        MPI_Finalize();
        return 1;
    }

    int rows_per_proc = N / size;

    double *A = NULL;                  
    double x[N];                      
    double A_local[rows_per_proc * N]; 
    double y_local[rows_per_proc];     
    double *y = NULL;                  

    if (rank == 0) {
        A = (double *)malloc(N * N * sizeof(double));
        y = (double *)malloc(N * sizeof(double));

        printf("--- Initial Matrix A (%dx%d) and Vector x (%d) ---\n", N, N, N);
        
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                A[i * N + j] = i + j + 1.0; 
                printf("%.1f ", A[i * N + j]);
            }
            printf("\n");
        }

        printf("\nVector x: ");
        for (int j = 0; j < N; j++) {
            x[j] = 2.0;
            printf("%.1f ", x[j]);
        }
        printf("\n\n---------------------------------------------\n");
    }


    MPI_Bcast(x, N, MPI_DOUBLE, 0, MPI_COMM_WORLD);


    MPI_Scatter(A, rows_per_proc * N, MPI_DOUBLE, 
                A_local, rows_per_proc * N, MPI_DOUBLE, 
                0, MPI_COMM_WORLD);

    for (int i = 0; i < rows_per_proc; i++) {
        y_local[i] = 0.0;
        for (int j = 0; j < N; j++) {
            y_local[i] += A_local[i * N + j] * x[j];
        }
    }
    MPI_Gather(y_local, rows_per_proc, MPI_DOUBLE, 
               y, rows_per_proc, MPI_DOUBLE, 
               0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Resulting Vector y = Ax:\n");
        for (int i = 0; i < N; i++) {
            printf("y[%d] = %.1f\n", i, y[i]);
        }

        free(A);
        free(y);
    }

    MPI_Finalize();
    return 0;
}