#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int rank, size;
    
    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int ls = size;

    int ld[ls];
    for (int i = 0; i < ls; i++) {
        ld[i] = rank * 10 + i;
    }

    int *gd = NULL;
    if (rank == 0) {
        gd = (int *)malloc(size * ls * sizeof(int));
    }

    MPI_Gather(ld, ls, MPI_INT, gd, ls, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Gathered array from all processes:\n");

        for (int i = 0; i < size * ls; i++) {
            printf("%d ", gd[i]);
        }
        printf("\n");

        free(gd);
    }

    MPI_Finalize();
    return 0;
}