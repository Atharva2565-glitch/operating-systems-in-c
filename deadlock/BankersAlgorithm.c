/*
 * Banker's Algorithm — deadlock avoidance.
 *
 * 1) Safety check: can every process finish in some order, given its
 *    maximum claim? Prints a safe sequence if the state is safe.
 * 2) Resource request: a process asks for resources; the request is
 *    granted only if the resulting state is still safe (otherwise the
 *    process must wait and the tentative grant is rolled back).
 *
 * Input : processes & resources, Allocation matrix, Max matrix,
 *         Available vector, then a request (process, amount per resource)
 * Sample: classic 5-process / 3-resource state (see README)
 */

#include <stdio.h>
#include <string.h>

#define MAXP 32
#define MAXR 16

/* Safety algorithm. Returns 1 if safe (and fills seq), else 0. */
static int isSafe(int alloc[MAXP][MAXR], int need[MAXP][MAXR],
                  int avail[MAXR], int n, int m, int seq[]) {
    int work[MAXR], finish[MAXP], i, j;
    for (j = 0; j < m; j++) work[j] = avail[j];
    for (i = 0; i < n; i++) finish[i] = 0;

    int count = 0;
    int progressed = 1;
    while (progressed) {
        progressed = 0;
        for (i = 0; i < n; i++) {
            if (finish[i]) continue;
            int canRun = 1;
            for (j = 0; j < m; j++) {
                if (need[i][j] > work[j]) canRun = 0;
            }
            if (canRun) {
                for (j = 0; j < m; j++) work[j] += alloc[i][j];
                finish[i] = 1;
                seq[count++] = i;
                progressed = 1;
            }
        }
    }
    return count == n;
}

int main(void) {
    int n, m, i, j;
    static int alloc[MAXP][MAXR], maxv[MAXP][MAXR], need[MAXP][MAXR];
    static int avail[MAXR], seq[MAXP];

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

    printf("Enter Max matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            if (scanf("%d", &maxv[i][j]) != 1 || maxv[i][j] < 0) {
                printf("Invalid max value.\n");
                return 1;
            }

    printf("Enter Available resources (%d values): ", m);
    for (j = 0; j < m; j++) {
        if (scanf("%d", &avail[j]) != 1 || avail[j] < 0) {
            printf("Invalid available value.\n");
            return 1;
        }
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            need[i][j] = maxv[i][j] - alloc[i][j];
            if (need[i][j] < 0) {
                printf("Error: Allocation of P%d exceeds its Max claim.\n", i);
                return 1;
            }
        }
    }

    if (isSafe(alloc, need, avail, n, m, seq)) {
        printf("\nSystem is in a SAFE state.\nSafe Sequence: ");
        for (i = 0; i < n; i++) printf("P%d%s", seq[i], i + 1 < n ? " -> " : "\n");
    } else {
        printf("\nSystem is NOT in a safe state.\n");
        return 0;
    }

    /* --- Resource request handling --- */
    int pid;
    printf("\nEnter process number for request (0 to %d): ", n - 1);
    if (scanf("%d", &pid) != 1 || pid < 0 || pid >= n) {
        printf("Invalid process number.\n");
        return 1;
    }
    int req[MAXR];
    printf("Enter request (%d values): ", m);
    for (j = 0; j < m; j++) {
        if (scanf("%d", &req[j]) != 1 || req[j] < 0) {
            printf("Invalid request value.\n");
            return 1;
        }
    }

    for (j = 0; j < m; j++) {
        if (req[j] > need[pid][j]) {
            printf("Request exceeds P%d's remaining claim — denied.\n", pid);
            return 0;
        }
        if (req[j] > avail[j]) {
            printf("Not enough resources available — P%d must wait.\n", pid);
            return 0;
        }
    }

    /* Tentatively grant, test safety, roll back if unsafe */
    static int tAlloc[MAXP][MAXR], tNeed[MAXP][MAXR], tAvail[MAXR];
    memcpy(tAlloc, alloc, sizeof(alloc));
    memcpy(tNeed, need, sizeof(need));
    memcpy(tAvail, avail, sizeof(avail));
    for (j = 0; j < m; j++) {
        tAvail[j] -= req[j];
        tAlloc[pid][j] += req[j];
        tNeed[pid][j] -= req[j];
    }

    if (isSafe(tAlloc, tNeed, tAvail, n, m, seq)) {
        printf("Request granted safely.\nNew Safe Sequence: ");
        for (i = 0; i < n; i++) printf("P%d%s", seq[i], i + 1 < n ? " -> " : "\n");
    } else {
        printf("Request cannot be granted safely — rolled back. P%d must wait.\n", pid);
    }
    return 0;
}
