/*
 * Round Robin CPU Scheduling — preemptive, fixed time quantum.
 *
 * Ready processes run one after another in a circular queue; each gets
 * up to `quantum` time units per turn. Processes that arrive during a
 * slice join the queue before the preempted process rejoins.
 *
 * Input : number of processes, time quantum, then arrival & burst per process
 * Sample: 3 processes, quantum 4, bursts 24 / 3 / 3 (all arrival 0)
 *         -> avg waiting time = 5.67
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

static void enqueue(int *queue, int *tail, int n, int idx) {
    queue[*tail] = idx;
    *tail = (*tail + 1) % n;
}

int main(void) {
    int n, quantum, i, j;
    Process p[MAX];

    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of processes.\n");
        return 1;
    }
    printf("Enter time quantum: ");
    if (scanf("%d", &quantum) != 1 || quantum <= 0) {
        printf("Invalid time quantum.\n");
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

    /* Sort by arrival time (stable for equal arrivals) */
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (p[j].arrival < p[i].arrival) {
                Process tmp = p[i];
                p[i] = p[j];
                p[j] = tmp;
            }
        }
    }

    int queue[MAX];
    int head = 0, tail = 0, count = 0;
    int nextArrival = 0; /* index into arrival-sorted array */
    int completed = 0;
    int time = 0;
    int completionOrder[MAX];
    int completionCount = 0;

    while (completed < n) {
        if (count == 0) {
            if (time < p[nextArrival].arrival) time = p[nextArrival].arrival;
            while (nextArrival < n && p[nextArrival].arrival <= time) {
                enqueue(queue, &tail, n, nextArrival++);
                count++;
            }
        }

        int cur = queue[head];
        head = (head + 1) % n;
        count--;

        int slice = p[cur].remaining < quantum ? p[cur].remaining : quantum;
        time += slice;
        p[cur].remaining -= slice;

        /* New arrivals join the queue before the preempted process */
        while (nextArrival < n && p[nextArrival].arrival <= time) {
            enqueue(queue, &tail, n, nextArrival++);
            count++;
        }

        if (p[cur].remaining == 0) {
            p[cur].finish = time;
            completionOrder[completionCount++] = p[cur].id;
            completed++;
        } else {
            enqueue(queue, &tail, n, cur);
            count++;
        }
    }

    double totalWt = 0, totalTat = 0;
    printf("\nProcess\tAT\tBT\tWT\tTAT\n");
    for (i = 1; i <= n; i++) {
        for (j = 0; j < n; j++) {
            if (p[j].id == i) {
                int tat = p[j].finish - p[j].arrival;
                int wt = tat - p[j].burst;
                totalWt += wt;
                totalTat += tat;
                printf("P%d\t%d\t%d\t%d\t%d\n", p[j].id, p[j].arrival,
                       p[j].burst, wt, tat);
            }
        }
    }

    printf("Completion order: ");
    for (i = 0; i < completionCount; i++) {
        printf("P%d%s", completionOrder[i], i + 1 < completionCount ? " -> " : "\n");
    }

    printf("\nAverage Waiting Time = %.2f", totalWt / n);
    printf("\nAverage Turnaround Time = %.2f\n", totalTat / n);
    return 0;
}
