#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int rank, size;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long long npoi = 1000000;
    long long tpoi = npoi * size;

    srand(time(NULL) + rank);

    double st = MPI_Wtime();

    long long lhit = 0;
    for (long long i = 0; i < npoi; i++) {
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;
        
        if ((x * x + (y * y)) <= 1.0) {
            lhit++;
        }
    }

    long long ghit = 0;

    MPI_Reduce(&lhit, &ghit, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    double et = MPI_Wtime();

    if (rank == 0) {
        double piest = 4.0 * (double)ghit / (double)tpoi;
        
        printf("Total Points Evaluated: %lld\n", tpoi);
        printf("Global Hits Found:     %lld\n", ghit);
        printf("Estimated Value of Pi: %f\n", piest);
        printf("Execution Time:        %f seconds\n", et - st);
    }

    MPI_Finalize();
    return 0;
}