#include <stdio.h>

struct process {
    int id;
    int arrivalTime;
    int burstTime;
    int priority;
    int remTime;
    int completionTime;
    int turnAroundTime;
    int waitingTime;
    int isComp;
};

void inputProcesses(struct process p[], int n, int needPriority, int resetRem, int resetComp) {
    int i;
    for (i = 0; i < n; i++) {
        p[i].id = i + 1;
        p[i].priority = 0;
        p[i].completionTime = 0;
        p[i].turnAroundTime = 0;
        p[i].waitingTime = 0;
        p[i].remTime = 0;
        p[i].isComp = 0;

        if (needPriority) {
            printf("Enter arrival time, burst time, and priority (lower = higher) for process P%d: ", i + 1);
            scanf("%d %d %d", &p[i].arrivalTime, &p[i].burstTime, &p[i].priority);
        } else {
            printf("Enter arrival time and burst time for process P%d: ", i + 1);
            scanf("%d %d", &p[i].arrivalTime, &p[i].burstTime);
        }

        if (resetRem) {
            p[i].remTime = p[i].burstTime;
        }
        if (resetComp) {
            p[i].isComp = 0;
        }
    }
}

void sortByArrivalTime(struct process p[], int n) {
    int i, j;
    struct process temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (p[j].arrivalTime > p[j + 1].arrivalTime) {
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }
}

void displayResults(const char *title, struct process p[], int n, int showPriority) {
    int i;
    int sumWT = 0, sumTAT = 0;
    double avgWT, avgTAT;

    printf("\n--- %s ---\n", title);
    if (showPriority) {
        printf("Process\tAT\tBT\tPrio\tCT\tTAT\tWT\n");
    } else {
        printf("Process\tAT\tBT\tCT\tTAT\tWT\n");
    }

    for (i = 0; i < n; i++) {
        sumWT += p[i].waitingTime;
        sumTAT += p[i].turnAroundTime;
        if (showPriority) {
            printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                   p[i].id,
                   p[i].arrivalTime,
                   p[i].burstTime,
                   p[i].priority,
                   p[i].completionTime,
                   p[i].turnAroundTime,
                   p[i].waitingTime);
        } else {
            printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
                   p[i].id,
                   p[i].arrivalTime,
                   p[i].burstTime,
                   p[i].completionTime,
                   p[i].turnAroundTime,
                   p[i].waitingTime);
        }
    }

    avgWT = (double)sumWT / n;
    avgTAT = (double)sumTAT / n;
    printf("Average Waiting Time: %.2f\n", avgWT);
    printf("Average Turn Around Time: %.2f\n", avgTAT);
}

void runFCFS(struct process p[], int n) {
    int i;
    int time = 0;

    sortByArrivalTime(p, n);

    for (i = 0; i < n; i++) {
        if (time < p[i].arrivalTime) {
            time = p[i].arrivalTime;
        }
        time += p[i].burstTime;
        p[i].completionTime = time;
        p[i].turnAroundTime = p[i].completionTime - p[i].arrivalTime;
        p[i].waitingTime = p[i].turnAroundTime - p[i].burstTime;
    }

    displayResults("FCFS Scheduling", p, n, 0);
}

void runSJN(struct process p[], int n) {
    int completed = 0;
    int time = 0;

    while (completed < n) {
        int i;
        int shortest = -1;

        for (i = 0; i < n; i++) {
            if (!p[i].isComp && p[i].arrivalTime <= time) {
                if (shortest == -1 ||
                    p[i].burstTime < p[shortest].burstTime ||
                    (p[i].burstTime == p[shortest].burstTime && p[i].arrivalTime < p[shortest].arrivalTime)) {
                    shortest = i;
                }
            }
        }

        if (shortest == -1) {
            int nextArrival = -1;
            for (i = 0; i < n; i++) {
                if (!p[i].isComp && (nextArrival == -1 || p[i].arrivalTime < nextArrival)) {
                    nextArrival = p[i].arrivalTime;
                }
            }
            time = nextArrival;
        } else {
            time += p[shortest].burstTime;
            p[shortest].completionTime = time;
            p[shortest].turnAroundTime = p[shortest].completionTime - p[shortest].arrivalTime;
            p[shortest].waitingTime = p[shortest].turnAroundTime - p[shortest].burstTime;
            p[shortest].isComp = 1;
            completed++;
        }
    }

    displayResults("SJN (Non-Preemptive) Scheduling", p, n, 0);
}

void runRoundRobin(struct process p[], int n, int quantum) {
    int curr = 0;
    int comp = 0;

    printf("\nExecution Order: | ");

    while (comp < n) {
        int i;
        int executedAny = 0;

        for (i = 0; i < n; i++) {
            if (p[i].remTime > 0 && p[i].arrivalTime <= curr) {
                executedAny = 1;
                if (p[i].remTime > quantum) {
                    printf("P%d | ", p[i].id);
                    curr += quantum;
                    p[i].remTime -= quantum;
                } else {
                    printf("P%d | ", p[i].id);
                    curr += p[i].remTime;
                    p[i].remTime = 0;
                    p[i].completionTime = curr;
                    p[i].turnAroundTime = p[i].completionTime - p[i].arrivalTime;
                    p[i].waitingTime = p[i].turnAroundTime - p[i].burstTime;
                    comp++;
                }
            }
        }

        if (!executedAny) {
            int nextArrival = -1;
            for (i = 0; i < n; i++) {
                if (p[i].remTime > 0 && (nextArrival == -1 || p[i].arrivalTime < nextArrival)) {
                    nextArrival = p[i].arrivalTime;
                }
            }
            if (nextArrival != -1 && nextArrival > curr) {
                curr = nextArrival;
            }
        }
    }

    printf("\n");
    displayResults("Round Robin Scheduling", p, n, 0);
}

void runPriority(struct process p[], int n) {
    int completed = 0;
    int time = 0;

    while (completed < n) {
        int i;
        int selected = -1;

        for (i = 0; i < n; i++) {
            if (!p[i].isComp && p[i].arrivalTime <= time) {
                if (selected == -1 ||
                    p[i].priority < p[selected].priority ||
                    (p[i].priority == p[selected].priority &&
                     (p[i].arrivalTime < p[selected].arrivalTime ||
                      (p[i].arrivalTime == p[selected].arrivalTime && p[i].id < p[selected].id)))) {
                    selected = i;
                }
            }
        }

        if (selected == -1) {
            int nextArrival = -1;
            for (i = 0; i < n; i++) {
                if (!p[i].isComp && (nextArrival == -1 || p[i].arrivalTime < nextArrival)) {
                    nextArrival = p[i].arrivalTime;
                }
            }
            time = nextArrival;
        } else {
            time += p[selected].burstTime;
            p[selected].completionTime = time;
            p[selected].turnAroundTime = p[selected].completionTime - p[selected].arrivalTime;
            p[selected].waitingTime = p[selected].turnAroundTime - p[selected].burstTime;
            p[selected].isComp = 1;
            completed++;
        }
    }

    displayResults("Priority (Non-Preemptive) Scheduling", p, n, 1);
}

int main(void) {
    int choice;

    do {
        printf("\n=== CPU Scheduling Menu ===\n");
        printf("1. First-Come, First-Served (FCFS)\n");
        printf("2. Shortest Job Next (SJN)\n");
        printf("3. Round Robin (RR)\n");
        printf("4. Priority Scheduling (Non-Preemptive)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 4) {
            int n;
            printf("Enter number of processes: ");
            scanf("%d", &n);

            if (n <= 0) {
                printf("Number of processes must be greater than 0.\n");
                continue;
            }

            struct process p[n];

            if (choice == 1) {
                inputProcesses(p, n, 0, 0, 0);
                runFCFS(p, n);
            } else if (choice == 2) {
                inputProcesses(p, n, 0, 0, 1);
                runSJN(p, n);
            } else if (choice == 3) {
                int quantum;
                inputProcesses(p, n, 0, 1, 0);
                printf("Enter time quantum: ");
                scanf("%d", &quantum);

                if (quantum <= 0) {
                    printf("Time quantum must be greater than 0.\n");
                    continue;
                }
                runRoundRobin(p, n, quantum);
            } else if (choice == 4) {
                inputProcesses(p, n, 1, 0, 1);
                runPriority(p, n);
            }
        } else if (choice == 5) {
            printf("Exiting program.\n");
        } else {
            printf("Invalid choice. Please select 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}