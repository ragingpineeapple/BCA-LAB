#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *file = fopen("process_data.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open 'process_data.txt'.\n");
        printf("Please run the program that creates the file first!\n");
        return 1;
    }

    char buffer[100];

    fgets(buffer, sizeof(buffer), file);
    fgets(buffer, sizeof(buffer), file);

    int count = 0;
    int pid, burst_time;

    while (fscanf(file, "%d\t%d", &pid, &burst_time) == 2) {
        count++;
    }

    fclose(file);

    printf("   Total Number of Processes: %d         \n", count);

    return 0;
}