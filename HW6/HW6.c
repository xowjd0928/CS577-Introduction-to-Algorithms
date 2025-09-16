#include <stdio.h>
#include <stdlib.h>

// Structure to store point data
typedef struct {
    int x;               // x-coordinate
    int index;           // original index in input
} Point;

// Function to compare points based on x-coordinates (for sorting)
int compare_x(const void *a, const void *b) {
    return ((Point *)a)->x - ((Point *)b)->x;
}

// Merge function to count inversions while sorting
long long merge_and_count(int *arr, int left, int mid, int right) {
    int i = left, j = mid + 1, k = 0;
    long long count = 0;
    int size_left = mid - left + 1;
    int size_right = right - mid;

    // Temporary arrays to hold the two halves
    int *left_arr = (int *)malloc(size_left * sizeof(int));
    int *right_arr = (int *)malloc(size_right * sizeof(int));

    // Copy data into temporary arrays
    for (int a = 0; a < size_left; a++)
        left_arr[a] = arr[left + a];
    for (int b = 0; b < size_right; b++)
        right_arr[b] = arr[mid + 1 + b];

    // Merge while counting inversions
    while (i <= mid && j <= right) {
        if (left_arr[i - left] <= right_arr[j - (mid + 1)]) {
            arr[left + k++] = left_arr[i - left];
            i++;
        } else {
            arr[left + k++] = right_arr[j - (mid + 1)];
            count += (mid - i + 1); // Count the number of inversions
            j++;
        }
    }

    // Copy remaining elements from left array (if any)
    while (i <= mid) {
        arr[left + k++] = left_arr[i - left];
        i++;
    }

    // Copy remaining elements from right array (if any)
    while (j <= right) {
        arr[left + k++] = right_arr[j - (mid + 1)];
        j++;
    }

    free(left_arr);
    free(right_arr);

    return count;
}

// Merge Sort function that also counts inversions
long long merge_sort_and_count(int *arr, int left, int right) {
    long long inv_count = 0;
    if (left < right) {
        int mid = left + (right - left) / 2;

        inv_count += merge_sort_and_count(arr, left, mid);
        inv_count += merge_sort_and_count(arr, mid + 1, right);
        inv_count += merge_and_count(arr, left, mid, right);
    }
    return inv_count;
}

int main() {
    int test_cases, n;
    scanf("%d", &test_cases);

    while (test_cases--) {
        scanf("%d", &n);

        Point top[n], bottom[n];
        int mapped_sequence[n];

        // Read top points
        for (int i = 0; i < n; i++) {
            scanf("%d", &top[i].x);
            top[i].index = i;
        }

        // Read bottom points
        for (int i = 0; i < n; i++) {
            scanf("%d", &bottom[i].x);
            bottom[i].index = i;
        }

        // Sort top points by x-coordinate
        qsort(top, n, sizeof(Point), compare_x);

        // Map bottom points to the corresponding indices in the sorted top order
        for (int i = 0; i < n; i++) {
            mapped_sequence[i] = bottom[top[i].index].x;
        }

        // Count the number of crossings (inversions)
        long long result = merge_sort_and_count(mapped_sequence, 0, n - 1);

        printf("%lld\n", result);
    }

    return 0;
}
