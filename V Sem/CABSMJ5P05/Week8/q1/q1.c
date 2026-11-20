#include <stdio.h>

#define N 10

int main(void) {
    int r[N] = {0, 3, 0, 2, 0, 6, 7, 5};
    int is_dead = 0;

    for (int i = 0; i < N; i++) {
        printf("%d ", r[i]);
    }
    printf("\n");

    for (int start = 1; start < N; start++) {
        int steps = 1;
        int current = r[start];

        while (steps <= N && current != 0) {
            if (current < 0 || current >= N) {
                is_dead = 1;
                break;
            }
            current = r[current];
            steps++;
        }

        if (steps > N || is_dead) {
            is_dead = 1;
            break;
        }
    }

    if (is_dead) {
        printf("Dead Lock\n");
    } else {
        printf("No Dead Lock\n");
    }

    return 0;
}