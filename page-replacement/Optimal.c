/*
 * Optimal Page Replacement (Belady's OPT).
 *
 * When a page fault occurs and memory is full, the page whose next use
 * is farthest in the future (or never) is evicted. Optimal, but not
 * implementable in a real OS — it is the benchmark others are judged by.
 *
 * Input : number of frames, number of references, then the reference string
 * Sample: 3 frames, refs 1 2 3 4 1 2 5 1 2 3 4 5  ->  7 page faults
 */

#include <stdio.h>

#define MAXF 32
#define MAXR 256
#define INF 1000000

int main(void) {
    int frames[MAXF], refs[MAXR];
    int nf, nr, i, j, k;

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

    printf("\nReference -> Frames\tStatus\n");
    for (i = 0; i < nr; i++) {
        int found = 0;
        for (j = 0; j < nf; j++) {
            if (frames[j] == refs[i]) found = 1;
        }

        if (!found) {
            faults++;
            int victim = -1, farthest = -1;
            for (j = 0; j < nf; j++) {
                if (frames[j] == -1) { victim = j; break; } /* empty slot first */
                int nextUse = INF;
                for (k = i + 1; k < nr; k++) {
                    if (refs[k] == frames[j]) { nextUse = k; break; }
                }
                if (nextUse > farthest) {
                    farthest = nextUse;
                    victim = j;
                }
            }
            frames[victim] = refs[i];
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
