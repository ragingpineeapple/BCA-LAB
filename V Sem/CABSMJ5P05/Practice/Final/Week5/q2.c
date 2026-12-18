#include <stdio.h>
#include <stdlib.h>

typedef struct Processes {
    int pid;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
} proc;

void gantt(struct Processes *p, int times[][2], int x);
void exec(struct Processes *p, int times[][2], int x);
void swap(struct Processes *x, struct Processes *y);
void bubble(struct Processes *p, int x);

int main(void) {
    int i, x;

    printf("\nEnter the number of processes: ");
    if (scanf("%d", &x) != 1 || x <= 0) {
        return 1;
    }

    int times[x][2];
    proc p[x];

    for (i = 0; i < x; i++) {
        p[i].pid = i;
        printf("\nEnter at, bt for process %d: ", i);
        scanf("%d %d", &p[i].at, &p[i].bt);
    }

    exec(p, times, x);
    gantt(p, times, x);

    return 0;
}

void gantt(struct Processes *p, int times[][2], int x) {
    int i;

    printf("\nGantt Chart:\n");
    for (i = 0; i < x; i++) {
        printf("| P%d ", p[i].pid);
    }
    printf("|\n");

    printf("%d", times[0][0]);
    for (i = 0; i < x; i++) {
        printf("    %d", times[i][1]);
    }
    printf("\n");
}

void exec(struct Processes *p, int times[][2], int x) {
    bubble(p, x);
    int current_time = 0, i;

    for (i = 0; i < x; i++) {
        if (current_time < p[i].at) {
            current_time = p[i].at;
        }
        times[i][0] = current_time;
        current_time += p[i].bt;
        times[i][1] = current_time;
        p[i].ct = current_time;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;
    }
}

void swap(struct Processes *x, struct Processes *y) {
    proc temp = *x;
    *x = *y;
    *y = temp;
}

void bubble(struct Processes *p, int x) {
    int swapped, i, j;

    for (i = 0; i < x - 1; i++) {
        swapped = 0;
        for (j = 0; j < x - 1 - i; j++) {
            if (p[j].at > p[j + 1].at) {
                swapped = 1;
                swap(&p[j], &p[j + 1]);
            }
        }
        if (swapped == 0) {
            break;
        }
    }
}