#include <stdio.h>
#include <stdlib.h>

#define MAX_PAGES 100
#define MAX_FRAMES 20

void printFrames(int frames[], int frameCount, int isHit) {
    printf("[ ");
    for (int i = 0; i < frameCount; i++) {
        if (frames[i] == -1)
            printf("- ");
        else
            printf("%d ", frames[i]);
    }
    printf("] -> %s\n", isHit ? "Hit" : "Page Fault");
}

int simulateFIFO(int pages[], int n, int frameCount) {
    int frames[MAX_FRAMES];
    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
    }

    int nextToReplace = 0; 
    int pageFaults = 0;

    printf("\n--- FIFO Simulation ---\n");
    for (int i = 0; i < n; i++) {
        int currentPage = pages[i];
        int hit = 0;

        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == currentPage) {
                hit = 1;
                break;
            }
        }

        if (!hit) {
            frames[nextToReplace] = currentPage;
            nextToReplace = (nextToReplace + 1) % frameCount;
            pageFaults++;
        }

        printf("Step %2d (Page %2d): ", i + 1, currentPage);
        printFrames(frames, frameCount, hit);
    }

    return pageFaults;
}

int simulateLRU(int pages[], int n, int frameCount) {
    int frames[MAX_FRAMES];
    int lastUsed[MAX_FRAMES];

    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
        lastUsed[i] = -1;
    }

    int pageFaults = 0;

    printf("\n--- LRU Simulation ---\n");
    for (int i = 0; i < n; i++) {
        int currentPage = pages[i];
        int hit = 0;
        int emptyIndex = -1;

        for (int j = 0; j < frameCount; j++) {
            if (frames[j] == currentPage) {
                hit = 1;
                lastUsed[j] = i;
                break;
            }
            if (frames[j] == -1 && emptyIndex == -1) {
                emptyIndex = j;
            }
        }

        if (!hit) {
            pageFaults++;
            if (emptyIndex != -1) {
                frames[emptyIndex] = currentPage;
                lastUsed[emptyIndex] = i;
            } else {
                int lruIndex = 0;
                for (int j = 1; j < frameCount; j++) {
                    if (lastUsed[j] < lastUsed[lruIndex]) {
                        lruIndex = j;
                    }
                }
                frames[lruIndex] = currentPage;
                lastUsed[lruIndex] = i;
            }
        }

        printf("Step %2d (Page %2d): ", i + 1, currentPage);
        printFrames(frames, frameCount, hit);
    }

    return pageFaults;
}

int main() {
    int n, frameCount;
    int pages[MAX_PAGES];

    printf("Enter number of page references (max %d): ", MAX_PAGES);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_PAGES) {
        printf("Invalid number of pages.\n");
        return 1;
    }

    printf("Enter the page reference string:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames (max %d): ", MAX_FRAMES);
    if (scanf("%d", &frameCount) != 1 || frameCount <= 0 || frameCount > MAX_FRAMES) {
        printf("Invalid number of frames.\n");
        return 1;
    }

    int fifoFaults = simulateFIFO(pages, n, frameCount);
    int lruFaults = simulateLRU(pages, n, frameCount);

    printf("Total Page References : %d\n", n);
    printf("Number of Frames      : %d\n", frameCount);
    printf("FIFO Page Faults      : %d (Hits: %d)\n", fifoFaults, n - fifoFaults);
    printf("LRU Page Faults       : %d (Hits: %d)\n", lruFaults, n - lruFaults);

    return 0;
}