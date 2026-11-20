#include <stdio.h>
#include <stdlib.h>

typedef struct Process {
	int pid;
	int at;
	int bt;
	int rem;
	int ct;
	int tat;
	int wt;
} Proc;

void rr(Proc *p, int x, int q);
void printp(Proc *p, int x);
void printMetrics(Proc *p, int x);

int main(void) {
	int x, i, q;

	printf("Enter number of processes: ");
	scanf("%d", &x);

	Proc p[x];

	for (i = 0; i < x; i++) {
		p[i].pid = i;
		printf("Enter at: ");
		scanf("%d", &p[i].at);
		printf("Enter bt: ");
		scanf("%d", &p[i].bt);
		p[i].rem = p[i].bt;
		p[i].ct = 0;
		p[i].tat = 0;
		p[i].wt = 0;
	}

	printf("Enter quantum time: ");
	scanf("%d", &q);

	printp(p, x);
	rr(p, x, q);
	printMetrics(p, x);

	return 0;
}

void printp(Proc *p, int x) {
	int i;

	printf("\nPID | AT | BT\n");
	for (i = 0; i < x; i++) {
		printf("%d   | %d  | %d\n", p[i].pid, p[i].at, p[i].bt);
	}
}

void rr(Proc *p, int x, int q) {
	int curr = 0, comp = 0, i;

	printf("\nGantt Chart:\n| ");
	while (comp < x) {
		int ranAny = 0;

		for (i = 0; i < x; i++) {
			if (p[i].rem > 0 && p[i].at <= curr) {
				ranAny = 1;
				if (p[i].rem > q) {
					printf("P%d | ", p[i].pid);
					curr += q;
					p[i].rem -= q;
				} else {
					printf("P%d | ", p[i].pid);
					curr += p[i].rem;
					p[i].ct = curr;
					p[i].rem = 0;
					comp++;
				}
			}
		}

		// If nothing has arrived yet at `curr`, jump to the next arrival
		if (!ranAny) {
			int nextAt = -1;
			for (i = 0; i < x; i++) {
				if (p[i].rem > 0) {
					if (nextAt == -1 || p[i].at < nextAt) {
						nextAt = p[i].at;
					}
				}
			}
			if (nextAt > curr) {
				printf("IDLE(%d->%d) | ", curr, nextAt);
				curr = nextAt;
			}
		}
	}
	printf("\n");
}

void printMetrics(Proc *p, int x) {
	int i;
	int sumTat = 0, sumWt = 0;

	printf("\nPID | AT | BT | CT | TAT | WT\n");
	for (i = 0; i < x; i++) {
		p[i].tat = p[i].ct - p[i].at;
		p[i].wt = p[i].tat - p[i].bt;
		sumTat += p[i].tat;
		sumWt += p[i].wt;

		printf("%d   | %d  | %d  | %d  | %d   | %d\n",
			p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
	}

	printf("\nAverage Turnaround Time: %.2f\n", (double)sumTat / x);
	printf("Average Waiting Time:    %.2f\n", (double)sumWt / x);
}