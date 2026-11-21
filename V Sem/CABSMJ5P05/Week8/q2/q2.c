#include <stdio.h>

int safeseq(int avail, int max[], int alloc[], int need[], int x);
int req(int p_id, int req_amt, int avail, int max[], int alloc[], int need[], int x);

int main(void) {

    int avail = 5;
    int x = 3;
    
    int max[]   = {7, 5, 6};
    
    int alloc[] = {0, 2, 3};
    
    int need[]  = {7, 3, 3};

    int result = req(1, 1, avail, max, alloc, need, x);
    
    if (result == 1) {
        printf("\nRequest granted safely!\n");
    } else {
        printf("\nRequest denied (unsafe or insufficient resources).\n");
    }

    return 0;
}

int safeseq(int avail, int max[], int alloc[], int need[], int x) {
    int comp = 0, i;
    int finish[x];
    int work = avail;
    
    for(i = 0; i < x; i++){
        finish[i] = 0;
    }

    int progress;
    do {
        progress = 0;
        for(i = 0; i < x; i++){
            if(finish[i] == 0 && need[i] <= work){
                work = work + alloc[i];
                finish[i] = 1;
                comp++;
                progress = 1;
                printf("P%d, ", i);
            }
        }
    } while(progress && comp < x);

    if(comp == x){
        return 1;
    }
    return 0;
}

int req(int p_id, int req_amt, int avail, int max[], int alloc[], int need[], int x) {
    if(req_amt > need[p_id]){
        return 0; 
    }
    else if(req_amt > avail){
        return 2; 
    }

    avail = avail - req_amt;
    alloc[p_id] = alloc[p_id] + req_amt;
    need[p_id] = need[p_id] - req_amt;

    if(safeseq(avail, max, alloc, need, x) == 1){
        return 1;
    }

    
    return 0;
}