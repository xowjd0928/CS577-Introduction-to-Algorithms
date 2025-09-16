#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_N 100000

typedef long long ll;  // Using long long to handle large results

ll merge_and_count(int arr[], int temp[], int left, int mid, int right) {
    int i = left, j = mid, k = left;
    ll inv_count = 0;

    while (i < mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
            inv_count += (mid - i);  // Count inversions
        }
    }

    while (i < mid)
        temp[k++] = arr[i++];
    while (j <= right)
        temp[k++] = arr[j++];

    for (i = left; i <= right; i++)
        arr[i] = temp[i];

    return inv_count;
}

ll merge_sort_and_count(int arr[], int temp[], int left, int right) {
    if (left >= right) return 0;

    int mid = (left + right) / 2;
    ll inv_count = 0;

    inv_count += merge_sort_and_count(arr, temp, left, mid);
    inv_count += merge_sort_and_count(arr, temp, mid + 1, right);
    inv_count += merge_and_count(arr, temp, left, mid + 1, right);

    return inv_count;
}

ll count_inversions(int arr[], int size) {
    int *temp = (int *)malloc(size * sizeof(int));
    if (!temp) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    ll result = merge_sort_and_count(arr, temp, 0, size - 1);
    free(temp);
    return result;
}

int main() {
    int k, j;
    if (scanf("%d", &k) != 1) return 1;

    while (k--) {
        if (scanf("%d", &j) != 1) return 1;
        int *arr = (int *)malloc(j * sizeof(int));
        if (!arr) {
            fprintf(stderr, "Memory allocation failed\n");
            return 1;
        }

        for (int i = 0; i < j; i++) {
            if (scanf("%d", &arr[i]) != 1) {
                free(arr);
                return 1;
            }
        }

        printf("%lld\n", count_inversions(arr, j));
        free(arr);
    }

    return 0;
}