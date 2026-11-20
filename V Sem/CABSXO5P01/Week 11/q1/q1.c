#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define THRESHOLD 10000

void merge(int arr[], int left, int mid, int right, int temp[]) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

void mergeSort(int arr[], int left, int right, int temp[]) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        if (right - left > THRESHOLD) {
            #pragma omp task shared(arr, temp)
            mergeSort(arr, left, mid, temp);

            #pragma omp task shared(arr, temp)
            mergeSort(arr, mid + 1, right, temp);

            #pragma omp taskwait
        } else {
            mergeSort(arr, left, mid, temp);
            mergeSort(arr, mid + 1, right, temp);
        }
        merge(arr, left, mid, right, temp);
    }
}

int main() {
    int n = 10000000;
    int *arr = (int *)malloc(n * sizeof(int));
    int *temp = (int *)malloc(n * sizeof(int));

    if (arr == NULL || temp == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000000;
    }

    printf("Sorting %d elements using OpenMP Merge Sort...\n", n);

    double start_time = omp_get_wtime();

    #pragma omp parallel
    {
        #pragma omp single
        {
            mergeSort(arr, 0, n - 1, temp);
        }
    }

    double end_time = omp_get_wtime();
    printf("Time taken: %f seconds\n", end_time - start_time);

    int is_sorted = 1;
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            is_sorted = 0;
            break;
        }
    }

    if (is_sorted) {
        printf("Array successfully sorted!\n");
    } else {
        printf("Sorting failed!\n");
    }

    free(arr);
    free(temp);
    return 0;
}