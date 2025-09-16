#include <stdio.h>
#include <stdlib.h>

// Structure to store intervals
typedef struct {
    int start;
    int end;
} Interval;

// Comparator function for sorting intervals by end time
int compare(const void *a, const void *b) {
    return ((Interval*)a)->end - ((Interval*)b)->end;
}

// Function to compute maximum number of non-overlapping intervals
int max_intervals(Interval jobs[], int n) {
    if (n == 0) return 0;

    // Sort intervals by end time
    qsort(jobs, n, sizeof(Interval), compare);

    int count = 1;  // Select the first job
    int last_end = jobs[0].end;

    for (int i = 1; i < n; i++) {
        if (jobs[i].start >= last_end) {
            count++;  // Select this job
            last_end = jobs[i].end;  // Update the last selected job's end time
        }
    }

    return count;
}

int main() {
    int k, n;
    
    // Read number of test instances
    scanf("%d", &k);

    while (k--) {
        // Read number of jobs
        scanf("%d", &n);
        
        Interval *jobs = (Interval *)malloc(n * sizeof(Interval));

        for (int i = 0; i < n; i++) {
            scanf("%d %d", &jobs[i].start, &jobs[i].end);
        }

        // Compute and print maximum number of non-overlapping intervals
        printf("%d\n", max_intervals(jobs, n));

        free(jobs);  // Free allocated memory
    }

    return 0;
}
