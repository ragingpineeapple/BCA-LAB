#include <stdio.h>

void simulate(const char* name, int mode, int blockSize[], int m, int processSize[], int n) {
    int alloc[n], used[m];
    for (int i = 0; i < n; i++) alloc[i] = -1;
    for (int j = 0; j < m; j++) used[j] = 0;

    for (int i = 0; i < n; i++) {
        int chosen = -1;
        for (int j = 0; j < m; j++) {
            if (!used[j] && blockSize[j] >= processSize[i]) {
                if (mode == 0) { 
                    chosen = j;
                    break;
                } else if (chosen == -1 || blockSize[j] < blockSize[chosen]) { // Best Fit
                    chosen = j;
                }
            }
        }
        if (chosen != -1) {
            alloc[i] = chosen;
            used[chosen] = 1;
        }
    }

    printf("\n%s\n", name);
    int internalFrag = 0, externalFrag = 0, unallocated = 0;

    for (int i = 0; i < n; i++) {
        if (alloc[i] != -1) {
            int b = alloc[i];
            int waste = blockSize[b] - processSize[i];
            internalFrag += waste;
            printf("P%d (%d) -> Block %d (%d) | Internal waste: %d\n",
                   i + 1, processSize[i], b + 1, blockSize[b], waste);
        } else {
            unallocated++;
            printf("P%d (%d) -> Not Allocated\n", i + 1, processSize[i]);
        }
    }

    printf("\nMemory Blocks:\n");
    for (int j = 0; j < m; j++) {
        int p = -1;
        for (int i = 0; i < n; i++) {
            if (alloc[i] == j) {
                p = i;
                break;
            }
        }

        if (p != -1) {
            printf("B%d [%d]: P%d (%d used, %d free)\n",
                   j + 1, blockSize[j], p + 1, processSize[p], blockSize[j] - processSize[p]);
        } else {
            printf("B%d [%d]: FREE\n", j + 1, blockSize[j]);
            externalFrag += blockSize[j];
        }
    }

    printf("\nInternal Fragmentation: %d\n", internalFrag);
    printf("External Fragmentation: %d\n", unallocated > 0 ? externalFrag : 0);
}

int main() {
    int blockSize[] = {200, 400, 150, 500};
    int processSize[] = {250, 120, 420, 180};
    int m = 4, n = 4;

    simulate("FIRST FIT", 0, blockSize, m, processSize, n);
    simulate("BEST FIT", 1, blockSize, m, processSize, n);

    return 0;
}