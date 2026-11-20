#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i;
    int head, total_movement = 0;

    printf("Enter the number of disk requests: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of requests.\n");
        return 1;
    }

    int requests[n];
    printf("Enter the track numbers:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }

    printf("Enter the initial position of the disk head: ");
    scanf("%d", &head);

    printf("\nExecution Sequence:\n");
    printf("%d", head);

    for (i = 0; i < n; i++) {
        printf(" -> %d", requests[i]);
        
        total_movement += abs(requests[i] - head);
        
        head = requests[i];
    }

    printf("\n\nTotal Head Movement = %d cylinders\n", total_movement);

    return 0;
}