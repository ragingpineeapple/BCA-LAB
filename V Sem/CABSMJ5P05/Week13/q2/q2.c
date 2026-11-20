#include <stdio.h>

#define TOTAL_BLOCKS 20
#define NUM_FILES 2
#define MAX_BLOCKS 6

typedef struct {
    char name[20];
    int indexBlock;
    int blockCount;
    int dataBlocks[MAX_BLOCKS];
} File;

int main() {
    int disk[TOTAL_BLOCKS] = {0};

    File files[NUM_FILES] = {
        {"report.txt", 3, 4, {1, 5, 8, 12}},
        {"notes.c",    7, 3, {2, 10, 15}}
    };

    for (int i = 0; i < NUM_FILES; i++) {
        disk[files[i].indexBlock] = 1;
        for (int j = 0; j < files[i].blockCount; j++) {
            disk[files[i].dataBlocks[j]] = 1;
        }
    }

    printf("Indexed File Allocation Table\n");
    for (int i = 0; i < NUM_FILES; i++) {
        printf("\nFile: %s | Index Block: %d\n", files[i].name, files[i].indexBlock);
        printf("  Logical Block -> Physical Data Block\n");
        for (int j = 0; j < files[i].blockCount; j++) {
            printf("        %d       ->         %d\n", j, files[i].dataBlocks[j]);
        }
    }

    printf("\nDisk Block Status (0=Free, 1=Allocated)\n");
    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        printf("B%d:%d  ", i, disk[i]);
        if ((i + 1) % 5 == 0) printf("\n");
    }

    return 0;
}