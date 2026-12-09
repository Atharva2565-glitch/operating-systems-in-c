/*
 * Disk Scheduling Algorithms: FCFS, SCAN and C-SCAN.
 *
 * The disk has cylinders 0..199. Given the current head position and a
 * queue of cylinder requests, each algorithm serves the requests in a
 * different order; we report the service order and the total head
 * movement (sum of distances the head travels, including trips to the
 * disk ends and wrap-around jumps for the SCAN variants).
 *
 * Input : algorithm choice (1=FCFS, 2=SCAN, 3=C-SCAN), number of requests,
 *         current head position, direction (left/right) for SCAN/C-SCAN,
 *         then the request queue
 * Sample (FCFS): head 53, queue 98 183 37 122 14 124 65 67 -> movement 640
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 64
#define DISK_END 199

static int cmpAsc(const void *a, const void *b) {
    return (*(const int *)a - *(const int *)b);
}

int main(void) {
    int choice, n, head, i, total = 0;
    int queue[MAX], sorted[MAX], seq[MAX];
    char direction[16] = "right";

    printf("Enter algorithm (1=FCFS, 2=SCAN, 3=C-SCAN): ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("Invalid choice.\n");
        return 1;
    }
    printf("Enter number of requests: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of requests.\n");
        return 1;
    }
    printf("Enter current head position: ");
    if (scanf("%d", &head) != 1 || head < 0 || head > DISK_END) {
        printf("Invalid head position.\n");
        return 1;
    }
    if (choice != 1) {
        printf("Enter direction (left/right): ");
        if (scanf("%15s", direction) != 1) {
            printf("Invalid direction.\n");
            return 1;
        }
        for (i = 0; direction[i]; i++) {
            if (direction[i] >= 'A' && direction[i] <= 'Z') {
                direction[i] = (char)(direction[i] - 'A' + 'a');
            }
        }
        if (strcmp(direction, "left") != 0 && strcmp(direction, "right") != 0) {
            printf("Direction must be left or right.\n");
            return 1;
        }
    }
    printf("Enter requests: ");
    for (i = 0; i < n; i++) {
        if (scanf("%d", &queue[i]) != 1 || queue[i] < 0 || queue[i] > DISK_END) {
            printf("Invalid request.\n");
            return 1;
        }
    }

    memcpy(sorted, queue, sizeof(int) * n);
    qsort(sorted, n, sizeof(int), cmpAsc);

    int seqCount = 0;
    if (choice == 1) { /* FCFS: original order */
        for (i = 0; i < n; i++) seq[seqCount++] = queue[i];
    } else if (choice == 2) { /* SCAN: go to the end, then reverse */
        if (strcmp(direction, "right") == 0) {
            for (i = 0; i < n; i++) if (sorted[i] >= head) seq[seqCount++] = sorted[i];
            seq[seqCount++] = DISK_END;
            for (i = n - 1; i >= 0; i--) if (sorted[i] < head) seq[seqCount++] = sorted[i];
        } else {
            for (i = n - 1; i >= 0; i--) if (sorted[i] <= head) seq[seqCount++] = sorted[i];
            seq[seqCount++] = 0;
            for (i = 0; i < n; i++) if (sorted[i] > head) seq[seqCount++] = sorted[i];
        }
    } else { /* C-SCAN: go to the end, jump to the other end, continue */
        if (strcmp(direction, "right") == 0) {
            for (i = 0; i < n; i++) if (sorted[i] >= head) seq[seqCount++] = sorted[i];
            seq[seqCount++] = DISK_END;
            seq[seqCount++] = 0;
            for (i = 0; i < n; i++) if (sorted[i] < head) seq[seqCount++] = sorted[i];
        } else {
            for (i = n - 1; i >= 0; i--) if (sorted[i] <= head) seq[seqCount++] = sorted[i];
            seq[seqCount++] = 0;
            seq[seqCount++] = DISK_END;
            for (i = n - 1; i >= 0; i--) if (sorted[i] > head) seq[seqCount++] = sorted[i];
        }
    }

    int prev = head;
    for (i = 0; i < seqCount; i++) {
        total += abs(seq[i] - prev);
        prev = seq[i];
    }

    printf("\nService order: %d (start)", head);
    for (i = 0; i < seqCount; i++) printf(" -> %d", seq[i]);
    printf("\nTotal head movement: %d\n", total);
    return 0;
}
