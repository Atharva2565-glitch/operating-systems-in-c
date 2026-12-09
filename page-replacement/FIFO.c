/*
 * FIFO Page Replacement.
 *
 * When a page fault occurs and memory is full, the page that has been
 * in memory the longest (oldest) is evicted — a simple circular queue.
 *
 * Input : number of frames, number of references, then the reference string
 * Sample: 3 frames, refs 1 2 3 4 1 2 5 1 2 3 4 5  ->  9 page faults
 */

#include <stdio.h>

#define MAXF 32
#define MAXR 256

int main(void) {
    int frames[MAXF], refs[MAXR];
    int nf, nr, i, j;

    printf("Enter number of frames: ");
    if (scanf("%d", &nf) != 1 || nf <= 0 || nf > MAXF) {
        printf("Invalid number of frames.\n");
        return 1;
    }
    printf("Enter number of references: ");
    if (scanf("%d", &nr) != 1 || nr <= 0 || nr > MAXR) {
        printf("Invalid number of references.\n");
        return 1;
    }
    printf("Enter reference string: ");
    for (i = 0; i < nr; i++) {
        if (scanf("%d", &refs[i]) != 1) {
            printf("Invalid reference at position %d.\n", i + 1);
            return 1;
        }
    }

    for (j = 0; j < nf; j++) frames[j] = -1;
    int faults = 0, hits = 0;
    int victim = 0; /* FIFO: next slot to replace moves in a circle */

    printf("\nReference -> Frames\tStatus\n");
    for (i = 0; i < nr; i++) {
        int found = 0;
        for (j = 0; j < nf; j++) {
            if (frames[j] == refs[i]) found = 1;
        }
        if (!found) {
            frames[victim] = refs[i];
            victim = (victim + 1) % nf;
            faults++;
        } else {
            hits++;
        }
        printf("%d -> [", refs[i]);
        for (j = 0; j < nf; j++) {
            if (frames[j] == -1) printf("- ");
            else printf("%d ", frames[j]);
        }
        printf("] %s\n", found ? "Hit" : "Fault");
    }

    printf("\nPage Faults: %d\n", faults);
    printf("Page Hits: %d\n", hits);
    return 0;
}
