#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start, end, weight;
} Job;

// Function to compare jobs based on end time (for sorting)
int compareJobs(const void *a, const void *b) {
    return ((Job *)a)->end - ((Job *)b)->end;
}

// Binary search to find the latest non-overlapping job
int find_latest_non_conflicting(Job jobs[], int index) {
    int low = 0, high = index - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (jobs[mid].end <= jobs[index].start) {
            if (jobs[mid + 1].end <= jobs[index].start)
                low = mid + 1;
            else
                return mid;
        } else {
            high = mid - 1;
        }
    }
    return -1; // No compatible job found
}

// Function to compute maximum weight using DP
int weighted_interval_scheduling(Job jobs[], int n) {
    // Sort jobs by end time
    qsort(jobs, n, sizeof(Job), compareJobs);

    // Compute latest non-overlapping job index for each job
    int *p = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        p[i] = find_latest_non_conflicting(jobs, i);
    }

    // DP table for storing max weight
    int *dp = (int *)malloc((n + 1) * sizeof(int));
    dp[0] = jobs[0].weight; // Base case: take the first job

    for (int i = 1; i < n; i++) {
        int include_weight = jobs[i].weight;
        if (p[i] != -1) {
            include_weight += dp[p[i]];
        }
        dp[i] = (dp[i - 1] > include_weight) ? dp[i - 1] : include_weight;
    }

    int result = dp[n - 1]; // Maximum weight schedule result

    // Free memory
    free(p);
    free(dp);

    return result;
}

int main() {
    int num_instances;
    scanf("%d", &num_instances);

    for (int t = 0; t < num_instances; t++) {
        int num_jobs;
        scanf("%d", &num_jobs);

        Job *jobs = (Job *)malloc(num_jobs * sizeof(Job));
        for (int i = 0; i < num_jobs; i++) {
            scanf("%d %d %d", &jobs[i].start, &jobs[i].end, &jobs[i].weight);
        }

        // Compute and print the maximum weight schedule
        printf("%d\n", weighted_interval_scheduling(jobs, num_jobs));

        // Free memory
        free(jobs);
    }

    return 0;
}
