/*
 * Worst Fit memory allocation.
 *
 * Each process is placed in the LARGEST free block, leaving the
 * biggest possible leftover fragment for future processes.
 *
 * Input : number of blocks + block sizes, then number of processes + sizes
 * Sample: blocks 100 500 200 300 600, processes 212 417 112 426
 *         -> P4 not allocated (no single block is big enough)
 */

#include <stdio.h>

#define MAX 64

int main(void) {
    int blocks[MAX], processes[MAX], remaining[MAX];
    int nb, np, i, j;

    printf("Enter number of blocks: ");
    if (scanf("%d", &nb) != 1 || nb <= 0 || nb > MAX) {
        printf("Invalid number of blocks.\n");
        return 1;
    }
    for (i = 0; i < nb; i++) {
        printf("Block %d size: ", i + 1);
        if (scanf("%d", &blocks[i]) != 1 || blocks[i] <= 0) {
            printf("Invalid block size.\n");
            return 1;
        }
        remaining[i] = blocks[i];
    }

    printf("Enter number of processes: ");
    if (scanf("%d", &np) != 1 || np <= 0 || np > MAX) {
        printf("Invalid number of processes.\n");
        return 1;
    }
    for (i = 0; i < np; i++) {
        printf("Process %d size: ", i + 1);
        if (scanf("%d", &processes[i]) != 1 || processes[i] <= 0) {
            printf("Invalid process size.\n");
            return 1;
        }
    }

    int allocated = 0;
    printf("\nWorst Fit allocation:\n");
    for (i = 0; i < np; i++) {
        int placed = -1;
        for (j = 0; j < nb; j++) {
            if (remaining[j] >= processes[i] &&
                (placed == -1 || remaining[j] > remaining[placed])) {
                placed = j; /* largest block available */
            }
        }
        if (placed >= 0) {
            allocated++;
            remaining[placed] -= processes[i];
            printf("Process %d (%d) -> Block %d (%d)\n", i + 1, processes[i],
                   placed + 1, blocks[placed]);
        } else {
            printf("Process %d (%d) -> Not Allocated\n", i + 1, processes[i]);
        }
    }
    printf("\nAllocated: %d of %d processes\n", allocated, np);
    return 0;
}
