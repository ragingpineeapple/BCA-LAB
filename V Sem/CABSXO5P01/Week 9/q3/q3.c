#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int rank, size;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    srand(time(NULL) + rank);

    int loco = rand() % 100;

    int gmax, gmin;

    MPI_Allreduce(&loco, &gmax, 1, MPI_INT, MPI_MAX, MPI_COMM_WORLD);

    MPI_Allreduce(&loco, &gmin, 1, MPI_INT, MPI_MIN, MPI_COMM_WORLD);

    printf("Process %d generated: %d | Global Max: %d | Global Min: %d\n", rank, loco, gmax, gmin);

    MPI_Finalize();
    return 0;
}