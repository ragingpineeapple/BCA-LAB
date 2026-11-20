#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

int main() {
    int n, i, j;
    int head, total_movement = 0;

    printf("Enter the number of disk requests: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of requests.\n");
        return 1;
    }

    int requests[n];
    bool visited[n];

    for (i = 0; i < n; i++) {
        visited[i] = false;
    }

    printf("Enter the request queue elements (track numbers):\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }

    printf("Enter the initial position of the disk head: ");
    scanf("%d", &head);

    printf("\nExecution Sequence:\n");
    printf("%d", head);

    for (i = 0; i < n; i++) {
        int min_distance = INT_MAX;
        int closest_index = -1;

        for (j = 0; j < n; j++) {
            if (!visited[j]) {
                int distance = abs(requests[j] - head);
                if (distance < min_distance) {
                    min_distance = distance;
                    closest_index = j;
                }
            }
        }

        visited[closest_index] = true;

        total_movement += min_distance;

        printf(" -> %d", requests[closest_index]);

        head = requests[closest_index];
    }

    printf("\n\nTotal Head Movement = %d cylinders\n", total_movement);

    return 0;
}