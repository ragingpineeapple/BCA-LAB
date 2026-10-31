#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int burst_time;
};

int main() {
    int n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);
    

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        printf("\nProcess %d:\n", i + 1);
        printf("  Enter PID: ");
        scanf("%d", &p[i].pid);
        printf("  Enter Burst Time: ");
        scanf("%d", &p[i].burst_time);
    }

    FILE *file = fopen("process_data.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open file for writing.\n");
        return 1;
    }

    fprintf(file, "PID\tBurst_Time\n");
    fprintf(file, "-------------------\n");

    for (int i = 0; i < n; i++) {
        fprintf(file, "%d\t%d\n", p[i].pid, p[i].burst_time);
    }

    fclose(file);
    printf("\nPIDs and Burst Times saved to 'process_data.txt'.\n");

    file = fopen("process_data.txt", "r");
    if (file != NULL) {
        char ch;
        while ((ch = fgetc(file)) != EOF) {
            putchar(ch);
        }
        fclose(file);
    }

    return 0;
}