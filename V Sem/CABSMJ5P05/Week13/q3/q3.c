#include <stdio.h>

#define TOTAL_BLOCKS 16

typedef struct {
    char name[16];
    int startBlock;
    int length;
} ContiguousFile;

typedef struct {
    char name[16];
    int startBlock;
    int nextBlock[TOTAL_BLOCKS];
} LinkedFile;

void simulateContiguous(ContiguousFile files[], int numFiles) {
    int disk[TOTAL_BLOCKS] = {0};

    printf("1. Contiguous File Allocation\n");
    for (int i = 0; i < numFiles; i++) {
        int start = files[i].startBlock;
        int len = files[i].length;
        int canAllocate = 1;

        if (start < 0 || start + len > TOTAL_BLOCKS) {
            canAllocate = 0;
        } else {
            for (int b = start; b < start + len; b++) {
                if (disk[b] != 0) {
                    canAllocate = 0;
                    break;
                }
            }
        }

        if (canAllocate) {
            for (int b = start; b < start + len; b++) {
                disk[b] = i + 1;
            }
            printf("File '%s' allocated contiguously: blocks %d to %d\n",
                   files[i].name, start, start + len - 1);
        } else {
            printf("File '%s' FAILED to allocate (needs %d contiguous blocks starting at %d)\n",
                   files[i].name, len, start);
        }
    }

    printf("Disk map [0=Free, 1..N=File ID]: ");
    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        printf("%d ", disk[i]);
    }
    printf("\n\n");
}

void simulateLinked(LinkedFile files[], int numFiles) {
    int disk[TOTAL_BLOCKS] = {0};

    printf("2. Linked File Allocation\n");
    for (int i = 0; i < numFiles; i++) {
        int curr = files[i].startBlock;
        printf("File '%s' chain: ", files[i].name);

        while (curr != -1) {
            if (curr < 0 || curr >= TOTAL_BLOCKS || disk[curr] != 0) {
                printf("[Invalid/Conflict at %d] ", curr);
                break;
            }
            disk[curr] = i + 1;
            printf("%d", curr);
            curr = files[i].nextBlock[curr];
            if (curr != -1) printf(" -> ");
        }
        printf("\n");
    }

    printf("Disk map [0=Free, 1..N=File ID]: ");
    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        printf("%d ", disk[i]);
    }
    printf("\n");
}

int main() {
    ContiguousFile cFiles[2] = {
        {"video.mp4", 2, 4},
        {"audio.mp3", 5, 3}
    };

    LinkedFile lFiles[2] = {
        {"video.mp4", 2, {-1, -1, 3, 4, 5, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}},
        {"audio.mp3", 8, {-1, -1, -1, -1, -1, -1, -1, -1, 11, -1, -1, 14, -1, -1, -1, -1}}
    };

    simulateContiguous(cFiles, 2);
    simulateLinked(lFiles, 2);

    return 0;
}