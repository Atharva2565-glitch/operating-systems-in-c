/*
 * FCFS CPU Scheduling (First Come First Served) — non-preemptive.
 *
 * Processes are executed in order of arrival time (ties: lower process
 * number first). The CPU idles until the next arrival when no process
 * is ready.
 *
 * Input : number of processes, then arrival time & burst time per process
 * Sample: 3  ->  0 24 / 0 3 / 0 3   (avg waiting time = 17.00)
 */

#include <stdio.h>
#include <string.h>

#define MAX 64

typedef struct {
    int id;
    int arrival;
    int burst;
    int waiting;
    int turnaround;
} Process;

int main(void) {
    int n, i, j;
    Process p[MAX];
    Process byId[MAX];
    int order[MAX];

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
    }

    /* Sort a copy by arrival time (stable: ties keep process-number order) */
    memcpy(byId, p, sizeof(Process) * n);
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (byId[j].arrival < byId[i].arrival) {
                Process tmp = byId[i];
                byId[i] = byId[j];
                byId[j] = tmp;
            }
        }
    }

    int time = 0;
    double totalWt = 0, totalTat = 0;
    for (i = 0; i < n; i++) {
        Process *pr = &byId[i];
        if (time < pr->arrival) time = pr->arrival; /* CPU idle until arrival */
        pr->waiting = time - pr->arrival;
        time += pr->burst;
        pr->turnaround = time - pr->arrival;
        order[i] = pr->id;
        totalWt += pr->waiting;
        totalTat += pr->turnaround;
    }

    /* Results table in process-number order */
    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (byId[j].id == i + 1) {
                printf("P%d\t%d\t%d\t%d\t%d\n", byId[j].id, byId[j].arrival,
                       byId[j].burst, byId[j].waiting, byId[j].turnaround);
            }
        }
    }

    printf("Execution order: ");
    for (i = 0; i < n; i++) printf("P%d%s", order[i], i + 1 < n ? " -> " : "\n");

    printf("\nAverage Waiting Time = %.2f", totalWt / n);
    printf("\nAverage Turnaround Time = %.2f\n", totalTat / n);
    return 0;
}
