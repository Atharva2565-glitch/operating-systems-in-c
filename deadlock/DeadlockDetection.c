/*
 * Deadlock Detection Algorithm (work/finish method).
 *
 * Given the current Allocation and outstanding Request matrices plus
 * Available resources, repeatedly find an unfinished process whose
 * request can be satisfied by Work; when it "finishes" it releases its
 * allocated resources. Any process still unfinished at the end is
 * part of the deadlock.
 *
 * Input : processes & resources, Allocation, Request, Available
 * Sample: 5 processes / 3 resources (see README) -> P1..P4 deadlocked,
 *         P0 can still finish.
 */

#include <stdio.h>

#define MAXP 32
#define MAXR 16

int main(void) {
    int n, m, i, j;
    static int alloc[MAXP][MAXR], request[MAXP][MAXR];
    static int avail[MAXR], work[MAXR], finish[MAXP];

    printf("Enter number of processes and resources: ");
    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || n > MAXP || m <= 0 || m > MAXR) {
        printf("Invalid size.\n");
        return 1;
    }

    printf("Enter Allocation matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            if (scanf("%d", &alloc[i][j]) != 1 || alloc[i][j] < 0) {
                printf("Invalid allocation value.\n");
                return 1;
            }

    printf("Enter Request matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            if (scanf("%d", &request[i][j]) != 1 || request[i][j] < 0) {
                printf("Invalid request value.\n");
                return 1;
            }

    printf("Enter Available resources (%d values): ", m);
    for (j = 0; j < m; j++) {
        if (scanf("%d", &avail[j]) != 1 || avail[j] < 0) {
            printf("Invalid available value.\n");
            return 1;
        }
    }

    for (j = 0; j < m; j++) work[j] = avail[j];

    /* A process requesting nothing can always finish */
    for (i = 0; i < n; i++) {
        finish[i] = 1;
        for (j = 0; j < m; j++) {
            if (request[i][j] != 0) finish[i] = 0;
        }
    }

    int progressed = 1;
    while (progressed) {
        progressed = 0;
        for (i = 0; i < n; i++) {
            if (finish[i]) continue;
            int canRun = 1;
            for (j = 0; j < m; j++) {
                if (request[i][j] > work[j]) canRun = 0;
            }
            if (canRun) {
                for (j = 0; j < m; j++) work[j] += alloc[i][j];
                finish[i] = 1;
                progressed = 1;
            }
        }
    }

    printf("\nFinished processes: ");
    int any = 0;
    for (i = 0; i < n; i++) {
        if (finish[i]) { printf("P%d ", i); any = 1; }
    }
    if (!any) printf("(none)");
    printf("\n");

    printf("Deadlocked processes: ");
    any = 0;
    for (i = 0; i < n; i++) {
        if (!finish[i]) { printf("P%d ", i); any = 1; }
    }
    if (!any) printf("None — no deadlock");
    printf("\n");
    return 0;
}
