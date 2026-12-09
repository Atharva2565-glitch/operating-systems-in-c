/*
 * SRTF CPU Scheduling (Shortest Remaining Time First) — preemptive SJF.
 *
 * Every time unit, the ready process with the least remaining burst
 * runs; a newly arriving shorter process preempts the current one.
 *
 * Input : number of processes, then arrival time & burst time per process
 * Sample: 4  ->  0 8 / 1 4 / 2 9 / 3 5   (avg waiting time = 6.50)
 */

#include <stdio.h>

#define MAX 64

typedef struct {
    int id;
    int arrival;
    int burst;
    int remaining;
    int finish;
} Process;

int main(void) {
    int n, i;
    Process p[MAX];

    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("P%d arrival time & burst time: ", i + 1);
        if (scanf("%d %d", &p[i].arrival, &p[i].burst) != 2 ||
            p[i].arrival < 0 || p[i].burst <= 0) {
            printf("Invalid input for P%d (arrival >= 0, burst > 0).\n", i + 1);
            return 1;
        }
        p[i].id = i + 1;
        p[i].remaining = p[i].burst;
        p[i].finish = -1;
    }

    int completed = 0;
    int time = 0;
    double totalWt = 0, totalTat = 0;

    while (completed < n) {
        int best = -1;
        for (i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {
                if (best == -1 || p[i].remaining < p[best].remaining) best = i;
            }
        }
        if (best == -1) { /* CPU idle — jump to the next arrival */
            int earliest = -1;
            for (i = 0; i < n; i++) {
                if (p[i].remaining > 0 &&
                    (earliest == -1 || p[i].arrival < earliest)) {
                    earliest = p[i].arrival;
                }
            }
            time = earliest;
            continue;
        }
        p[best].remaining--;
        time++;
        if (p[best].remaining == 0) {
            p[best].finish = time;
            completed++;
        }
    }

    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        int tat = p[i].finish - p[i].arrival;
        int wt = tat - p[i].burst;
        totalWt += wt;
        totalTat += tat;
        printf("P%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].arrival, p[i].burst, wt, tat);
    }

    printf("\nAverage Waiting Time = %.2f", totalWt / n);
    printf("\nAverage Turnaround Time = %.2f\n", totalTat / n);
    return 0;
}
