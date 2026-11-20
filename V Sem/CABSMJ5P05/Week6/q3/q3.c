#include <stdio.h>

struct process {
	int id;
	int arrivalTime;
	int burstTime;
	int turnAroundTime;
	int waitingTime;
	int isComp;
};

void inputProcess(struct process p[], int n) {
	for (int i = 0; i < n; i++) {
		p[i].id = i + 1;
		p[i].isComp = 0;
		printf("Enter arrival time and burst time for process %d: ", i + 1);
		scanf("%d %d", &p[i].arrivalTime, &p[i].burstTime);
	}
}

void calculateTime(struct process q[], int n) {
	int time = 0;
	for (int i = 0; i < n; i++) {
		if (time < q[i].arrivalTime) {
			time = q[i].arrivalTime;
		}
		time += q[i].burstTime;
		q[i].turnAroundTime = time - q[i].arrivalTime;
		q[i].waitingTime = q[i].turnAroundTime - q[i].burstTime;
	}
}

void SJN(struct process p[], struct process q[], int n) {
	int time = 0;
	int completed = 0;

	while (completed < n) {
		int shortest = -1;
		for (int j = 0; j < n; j++) {
			if (!p[j].isComp && p[j].arrivalTime <= time) {
				if (shortest == -1 || p[j].burstTime < p[shortest].burstTime) {
					shortest = j;
				}
			}
		}

		if (shortest == -1) {
			int nextArrival = -1;
			for (int j = 0; j < n; j++) {
				if (!p[j].isComp) {
					if (nextArrival == -1 || p[j].arrivalTime < nextArrival) {
						nextArrival = p[j].arrivalTime;
					}
				}
			}
			time = nextArrival;
			continue;
		}

		p[shortest].isComp = 1;
		time += p[shortest].burstTime;
		q[completed] = p[shortest];
		completed++;
	}
}

void displayAllProcesses(struct process p[], int n) {
	double avgWT, avgTAT;
	int sumWT = 0, sumTAT = 0;
	printf("\nProcess\tArrivalTime\tBurstTime\tTAT\tWaitingTime\n");
	for (int i = 0; i < n; i++) {
		sumWT += p[i].waitingTime;
		sumTAT += p[i].turnAroundTime;

		printf("P%d\t%d\t\t%d\t\t%d\t\t%d\n",
			p[i].id,
			p[i].arrivalTime,
			p[i].burstTime,
			p[i].turnAroundTime,
			p[i].waitingTime);
	}
	avgWT = (double)sumWT / n;
	avgTAT = (double)sumTAT / n;
	printf("Average Waiting Time: %.2f\nAverage Turn Around Time: %.2f\n", avgWT, avgTAT);
}

int main() {
	int n;
	printf("Enter number of processes: ");
	scanf("%d", &n);

	struct process p[n];
	struct process q[n];
	inputProcess(p, n);
	SJN(p, q, n);
	calculateTime(q, n);
	printf("\nSJN:\n");
	displayAllProcesses(q, n);

	return 0;
}