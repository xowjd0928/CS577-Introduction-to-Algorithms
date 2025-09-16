#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_CACHE 2000
#define MAX_PAGES 100000

// Function to find the page that is used furthest in the future
int find_furthest(int cache[], int cache_size, int requests[], int request_count, int current_index) {
    int farthest_page_index = -1, farthest_use = -1;

    for (int i = 0; i < cache_size; i++) {
        int page = cache[i];
        int found_future_use = 0;
        int future_index = request_count; // Default: assume it's never used again

        // Search for the next occurrence of the page
        for (int j = current_index + 1; j < request_count; j++) {
            if (requests[j] == page) {
                found_future_use = 1;
                future_index = j;
                break;
            }
        }

        // Select the page used furthest in the future or never used again
        if (future_index > farthest_use) {
            farthest_use = future_index;
            farthest_page_index = i;
        }
    }

    return farthest_page_index; // Return index of the page to be replaced
}

int furthest_in_future(int cache_size, int requests[], int request_count) {
    int *cache = (int *)malloc(cache_size * sizeof(int));
    if (!cache) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    int cache_count = 0, page_faults = 0;

    for (int i = 0; i < request_count; i++) {
        int page = requests[i];
        bool in_cache = false;

        // Check if the page is already in cache
        for (int j = 0; j < cache_count; j++) {
            if (cache[j] == page) {
                in_cache = true;
                break;
            }
        }

        if (!in_cache) {
            page_faults++;
            if (cache_count < cache_size) {
                cache[cache_count++] = page;
            } else {
                int replace_index = find_furthest(cache, cache_size, requests, request_count, i);
                cache[replace_index] = page;
            }
        }
    }

    free(cache);
    return page_faults;
}

int main() {
    int num_instances;

    if (scanf("%d", &num_instances) != 1 || num_instances <= 0) {
        fprintf(stderr, "Error: Invalid number of instances.\n");
        return 1;
    }

    int *results = (int *)malloc(num_instances * sizeof(int));
    if (!results) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < num_instances; i++) {
        int cache_size, request_count;

        if (scanf("%d", &cache_size) != 1 || cache_size < 1 || cache_size > MAX_CACHE) {
            fprintf(stderr, "Error: Invalid cache size.\n");
            free(results);
            return 1;
        }

        if (scanf("%d", &request_count) != 1 || request_count < 1 || request_count > MAX_PAGES) {
            fprintf(stderr, "Error: Invalid request count.\n");
            free(results);
            return 1;
        }

        int *requests = (int *)malloc(request_count * sizeof(int));
        if (!requests) {
            fprintf(stderr, "Memory allocation failed.\n");
            free(results);
            return 1;
        }

        for (int j = 0; j < request_count; j++) {
            if (scanf("%d", &requests[j]) != 1) {
                fprintf(stderr, "Error: Invalid page request input.\n");
                free(requests);
                free(results);
                return 1;
            }
        }

        results[i] = furthest_in_future(cache_size, requests, request_count);
        free(requests);
    }

    for (int i = 0; i < num_instances; i++) {
        printf("%d\n", results[i]);
    }

    free(results);
    return 0;
}