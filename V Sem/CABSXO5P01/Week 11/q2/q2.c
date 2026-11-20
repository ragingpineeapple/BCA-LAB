#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void merge(int *arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) {
        arr[k++] = L[i++];
    }

    while (j < n2) {
        arr[k++] = R[j++];
    }

    free(L);
    free(R);
}

void mergeSort(int *arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int* mergeSortedArrays(int *arr1, int n1, int *arr2, int n2) {
    int *result = (int *)malloc((n1 + n2) * sizeof(int));
    int i = 0, j = 0, k = 0;
    
    while (i < n1 && j < n2) {
        if (arr1[i] <= arr2[j]) {
            result[k++] = arr1[i++];
        } else {
            result[k++] = arr2[j++];
        }
    }
    while (i < n1) result[k++] = arr1[i++];
    while (j < n2) result[k++] = arr2[j++];
    
    return result;
}

int main(int argc, char **argv) {
    int rank, size;
    int n = 16;
    int *original_array = NULL;
    int *local_array = NULL;
    int local_n;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    local_n = n / size;
    local_array = (int *)malloc(local_n * sizeof(int));

    if (rank == 0) {
        original_array = (int *)malloc(n * sizeof(int));
        printf("Unsorted array: ");
        srand(time(NULL));
        for (int i = 0; i < n; i++) {
            original_array[i] = rand() % 100;
            printf("%d ", original_array[i]);
        }
        printf("\n");
    }

    MPI_Scatter(original_array, local_n, MPI_INT, local_array, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    mergeSort(local_array, 0, local_n - 1);

    int current_n = local_n;
    int step = 1;
    while (step < size) {
        if (rank % (2 * step) == 0) {
            if (rank + step < size) {
                int incoming_n = current_n;
                int *incoming_array = (int *)malloc(incoming_n * sizeof(int));
                
                MPI_Recv(incoming_array, incoming_n, MPI_INT, rank + step, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                int *merged = mergeSortedArrays(local_array, current_n, incoming_array, incoming_n);
                free(local_array);
                free(incoming_array);

                local_array = merged;
                current_n += incoming_n;
            }
        } else {
            int target = rank - step;
            MPI_Send(local_array, current_n, MPI_INT, target, 0, MPI_COMM_WORLD);
            free(local_array);
            break; 
        }
        step *= 2;
    }

    if (rank == 0) {
        printf("Sorted array:   ");
        for (int i = 0; i < n; i++) {
            printf("%d ", local_array[i]);
        }
        printf("\n");
        free(original_array);
        free(local_array);
    }

    MPI_Finalize();
    return 0;
}