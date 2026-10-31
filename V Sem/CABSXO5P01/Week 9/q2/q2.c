#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int rank, size;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int ls = size;
    int tot = size * size;

    int rec[ls];

    int *sen = NULL;
    if (rank == 0) {
        sen = (int *)malloc(tot * sizeof(int));
        
        printf("Elements: \n");
        for (int i = 0; i < tot; i++) {
            sen[i] = i + 1;
            printf("%d ", sen[i]);
        }
        printf("\n");
    }

    MPI_Scatter(sen, ls, MPI_INT, rec, ls, MPI_INT, 0, MPI_COMM_WORLD);

    printf("Process %d received: ", rank);

    for (int i = 0; i < ls; i++) {
        printf("%d ", rec[i]);
    }
    printf("\n");

    if (rank == 0) {
        free(sen);
    }

    MPI_Finalize();
    return 0;
}