/*
 * HRRN CPU Scheduling (Highest Response Ratio Next) — non-preemptive.
 *
 * Response ratio = (waiting time + burst time) / burst time.
 * The ready process with the highest ratio runs next, which prevents
 * long-burst processes from starving (their ratio grows while waiting).
 *
 * Input : number of processes, then arrival time & burst time per process
 * Sample: 3  ->  0 3 / 0 6 / 0 4   (order P1 -> P3 -> P2)
 */

#include <stdio.h>

#define MAX 64

typedef struct {
    int id;
    int arrival;
    int burst;
    int waiting;
    int turnaround;
    int done;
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
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].done = 0;
    }

    int order[MAX];
    int orderCount = 0;
    int completed = 0;
    int time = 0;
    double totalWt = 0, totalTat = 0;

    while (completed < n) {
        int best = -1;
        double bestRatio = -1.0;
        for (i = 0; i < n; i++) {
            if (p[i].done || p[i].arrival > time) continue;
            double ratio = (double)(time - p[i].arrival + p[i].burst) / p[i].burst;
            if (best == -1 || ratio > bestRatio + 1e-9) {
                best = i;
                bestRatio = ratio;
            }
        }
        if (best == -1) { /* nothing ready — jump to the next arrival */
            int earliest = -1;
            for (i = 0; i < n; i++) {
                if (!p[i].done && (earliest == -1 || p[i].arrival < earliest)) {
                    earliest = p[i].arrival;
                }
            }
            time = earliest;
            continue;
        }
        p[best].waiting = time - p[best].arrival;
        time += p[best].burst;
        p[best].turnaround = time - p[best].arrival;
        p[best].done = 1;
        order[orderCount++] = p[best].id;
        totalWt += p[best].waiting;
        totalTat += p[best].turnaround;
        completed++;
    }

    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].arrival, p[i].burst,
               p[i].waiting, p[i].turnaround);
    }

    printf("Execution order: ");
    for (i = 0; i < n; i++) printf("P%d%s", order[i], i + 1 < n ? " -> " : "\n");

    printf("\nAverage Waiting Time = %.2f", totalWt / n);
    printf("\nAverage Turnaround Time = %.2f\n", totalTat / n);
    return 0;
}
