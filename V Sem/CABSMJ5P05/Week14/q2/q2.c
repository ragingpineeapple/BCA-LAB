#include <stdio.h>
#include <stdbool.h>

#define MAX_P 10
#define MAX_R 10 

void printState(int p, int r, int avail[], int max[][MAX_R], int alloc[][MAX_R], int need[][MAX_R]);
int safeseq(int avail[], int alloc[][MAX_R], int need[][MAX_R], int p, int r);
int req(int p_id, int req_amt[], int avail[], int alloc[][MAX_R], int need[][MAX_R], int p, int r);
void detectDeadlock(int avail[], int alloc[][MAX_R], int request[][MAX_R], int p, int r);

int main(void) {
    int p = 3;
    int r = 3;

    int avail[MAX_R] = {3, 3, 2};

    int max[MAX_P][MAX_R] = {
        {7, 5, 3}, // P0
        {3, 2, 2}, // P1
        {9, 0, 2}  // P2
    };

    int alloc[MAX_P][MAX_R] = {
        {0, 1, 0}, // P0
        {2, 0, 0}, // P1
        {3, 0, 2}  // P2
    };

    int need[MAX_P][MAX_R];
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < r; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    int choice;
    while (1) {
        printf("\nBanker's Algorithm & Deadlock Detector\n");
        printf("1. View Current System State\n");
        printf("2. Check Current Safe Sequence (Banker's Safety)\n");
        printf("3. Make Dynamic Resource Request\n");
        printf("4. Run Deadlock Detection\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printState(p, r, avail, max, alloc, need);
        } 
        else if (choice == 2) {
            printf("Checking safety: ");
            if (safeseq(avail, alloc, need, p, r)) {
                printf("-> System is in a SAFE state.\n");
            } else {
                printf("-> System is in an UNSAFE state!\n");
            }
        } 
        else if (choice == 3) {
            int p_id;
            int req_amt[MAX_R];
            printf("Enter Process ID (0 to %d): ", p - 1);
            scanf("%d", &p_id);

            if (p_id < 0 || p_id >= p) {
                printf("Invalid Process ID.\n");
                continue;
            }

            printf("Enter request vector (%d integers): ", r);
            for (int j = 0; j < r; j++) {
                scanf("%d", &req_amt[j]);
            }

            int result = req(p_id, req_amt, avail, alloc, need, p, r);
            if (result == 1) {
                printf("\n-> Request GRANTED safely! Resources allocated.\n");
            } else if (result == 0) {
                printf("\n-> Request DENIED: Exceeds declared maximum need.\n");
            } else if (result == 2) {
                printf("\n-> Request DENIED: Insufficient available resources (Process must wait).\n");
            } else if (result == -1) {
                printf("\n-> Request DENIED: Granting leads to an UNSAFE state. Rolled back.\n");
            }
        } 
        else if (choice == 4) {
            int active_req[MAX_P][MAX_R];
            printf("\nEnter current pending Request matrix (%d processes x %d resources):\n", p, r);
            for (int i = 0; i < p; i++) {
                printf("P%d pending request: ", i);
                for (int j = 0; j < r; j++) {
                    scanf("%d", &active_req[i][j]);
                }
            }
            detectDeadlock(avail, alloc, active_req, p, r);
        } 
        else if (choice == 5) {
            break;
        } 
        else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}

void printState(int p, int r, int avail[], int max[][MAX_R], int alloc[][MAX_R], int need[][MAX_R]) {
    printf("\nAvailable: [ ");
    for (int j = 0; j < r; j++) printf("%d ", avail[j]);
    printf("]\n\n");

    printf("PID\tAlloc\t\tMax\t\tNeed\n");
    for (int i = 0; i < p; i++) {
        printf("P%d\t", i);
        for (int j = 0; j < r; j++) printf("%d ", alloc[i][j]);
        printf("\t\t");
        for (int j = 0; j < r; j++) printf("%d ", max[i][j]);
        printf("\t\t");
        for (int j = 0; j < r; j++) printf("%d ", need[i][j]);
        printf("\n");
    }
}

int safeseq(int avail[], int alloc[][MAX_R], int need[][MAX_R], int p, int r) {
    int comp = 0;
    int finish[MAX_P] = {0};
    int work[MAX_R];
    int safe_order[MAX_P];

    for (int j = 0; j < r; j++) {
        work[j] = avail[j];
    }

    int progress;
    do {
        progress = 0;
        for (int i = 0; i < p; i++) {
            if (finish[i] == 0) {
                bool can_allocate = true;
                for (int j = 0; j < r; j++) {
                    if (need[i][j] > work[j]) {
                        can_allocate = false;
                        break;
                    }
                }

                if (can_allocate) {
                    for (int j = 0; j < r; j++) {
                        work[j] += alloc[i][j];
                    }
                    finish[i] = 1;
                    safe_order[comp++] = i;
                    progress = 1;
                }
            }
        }
    } while (progress && comp < p);

    if (comp == p) {
        printf("Safe Sequence: < ");
        for (int i = 0; i < p; i++) {
            printf("P%d ", safe_order[i]);
        }
        printf(">\n");
        return 1;
    }
    return 0;
}

int req(int p_id, int req_amt[], int avail[], int alloc[][MAX_R], int need[][MAX_R], int p, int r) {
    for (int j = 0; j < r; j++) {
        if (req_amt[j] > need[p_id][j]) {
            return 0;
        }
    }


    for (int j = 0; j < r; j++) {
        if (req_amt[j] > avail[j]) {
            return 2;
        }
    }

    for (int j = 0; j < r; j++) {
        avail[j] -= req_amt[j];
        alloc[p_id][j] += req_amt[j];
        need[p_id][j] -= req_amt[j];
    }

    if (safeseq(avail, alloc, need, p, r) == 1) {
        return 1;
    }

    for (int j = 0; j < r; j++) {
        avail[j] += req_amt[j];
        alloc[p_id][j] -= req_amt[j];
        need[p_id][j] += req_amt[j];
    }

    return -1;
}

void detectDeadlock(int avail[], int alloc[][MAX_R], int request[][MAX_R], int p, int r) {
    int work[MAX_R];
    int finish[MAX_P];

    for (int j = 0; j < r; j++) {
        work[j] = avail[j];
    }

    for (int i = 0; i < p; i++) {
        bool has_alloc = false;
        for (int j = 0; j < r; j++) {
            if (alloc[i][j] > 0) {
                has_alloc = true;
                break;
            }
        }
        finish[i] = has_alloc ? 0 : 1;
    }

    int progress;
    do {
        progress = 0;
        for (int i = 0; i < p; i++) {
            if (finish[i] == 0) {
                bool can_satisfy = true;
                for (int j = 0; j < r; j++) {
                    if (request[i][j] > work[j]) {
                        can_satisfy = false;
                        break;
                    }
                }

                if (can_satisfy) {
                    for (int j = 0; j < r; j++) {
                        work[j] += alloc[i][j];
                    }
                    finish[i] = 1;
                    progress = 1;
                }
            }
        }
    } while (progress);

    bool deadlock_found = false;
    printf("\nDeadlock Detection Result: ");
    for (int i = 0; i < p; i++) {
        if (finish[i] == 0) {
            if (!deadlock_found) {
                printf("DEADLOCK DETECTED! Deadlocked processes: ");
                deadlock_found = true;
            }
            printf("P%d ", i);
        }
    }

    if (!deadlock_found) {
        printf("No deadlock detected. System is clear.\n");
    } else {
        printf("\n");
    }
}