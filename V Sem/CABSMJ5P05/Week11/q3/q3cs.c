#include <stdio.h>
#include <stdlib.h>

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;

        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }

        if (swapped!=1) {
            break;
        }
    }
}

int main() {
    int n, i, j;
    int head, disk_size, direction, total_movement = 0;

    printf("Enter the number of disk requests: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of requests.\n");
        return 1;
    }

    printf("Enter the total number of cylinders (disk size): ");
    if (scanf("%d", &disk_size) != 1 || disk_size <= 1) {
        printf("Invalid disk size.\n");
        return 1;
    }

    int requests[n];
    printf("Enter the request queue elements (track numbers):\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }

    printf("Enter the initial position of the disk head: ");
    scanf("%d", &head);

    direction = 0;

    int left[n], right[n];
    int left_count = 0, right_count = 0;

    for (i = 0; i < n; i++) {
        if (requests[i] < head) {
            left[left_count++] = requests[i];
        } else {
            right[right_count++] = requests[i];
        }
    }

    bubble_sort(left, left_count);
    bubble_sort(right, right_count);

    printf("\nExecution Sequence:\n");
    printf("%d", head);

    if (direction == 1) {
        for (i = 0; i < right_count; i++) {
            total_movement += abs(right[i] - head);
            head = right[i];
            printf(" -> %d", head);
        }

        if (left_count > 0) {
            total_movement += abs((disk_size - 1) - head);
            head = disk_size - 1;
            printf(" -> %d", head);

            total_movement += abs((disk_size - 1) - 0);
            head = 0;
            printf(" -> %d", head);

            for (j = 0; j < left_count; j++) {
                total_movement += abs(left[j] - head);
                head = left[j];
                printf(" -> %d", head);
            }
        }
    } else {
        for (i = left_count - 1; i >= 0; i--) {
            total_movement += abs(head - left[i]);
            head = left[i];
            printf(" -> %d", head);
        }

        if (right_count > 0) {
            total_movement += abs(head - 0);
            head = 0;
            printf(" -> %d", head);

            total_movement += abs((disk_size - 1) - 0);
            head = disk_size - 1;
            printf(" -> %d", head);

            for (j = right_count - 1; j >= 0; j--) {
                total_movement += abs(head - right[j]);
                head = right[j];
                printf(" -> %d", head);
            }
        }
    }

    printf("\n\nTotal Head Movement = %d cylinders\n", total_movement);

    return 0;
}