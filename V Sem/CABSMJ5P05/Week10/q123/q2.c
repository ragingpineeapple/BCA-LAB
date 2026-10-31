#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int burst_time;
};

int main() {
    FILE *file = fopen("process_data.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open 'process_data.txt'.\n");
        printf("Please run the program that creates and writes to the file first!\n");
        return 1;
    }

    char buffer[100];

    fgets(buffer, sizeof(buffer), file);
    fgets(buffer, sizeof(buffer), file);

    struct Process p[100];
    int count = 0;

    while (fscanf(file, "%d\t%d", &p[count].pid, &p[count].burst_time) == 2) {
        count++;
    }

    fclose(file);

    if (count == 0) {
        printf("The file is empty or formatted incorrectly.\n");
        return 0;
    }


    for (int i = 0; i < count; i++) {
        printf("  %d \t\t%d \t\t%d\n", i + 1, p[i].pid, p[i].burst_time);
    }

    return 0;
}