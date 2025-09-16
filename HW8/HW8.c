#include <stdio.h>
#include <stdlib.h>

// Function to return the maximum of two numbers
int getMax(int a, int b) {
    return (a > b) ? a : b;
}

// Optimized 1D DP Knapsack function (Space Complexity: O(maxWeight))
int computeKnapsack(int maxWeight, int weights[], int values[], int numItems) {
    int *dpArray = (int *)calloc(maxWeight + 1, sizeof(int)); // Initialize DP array with 0

    // Iterate over items
    for (int i = 0; i < numItems; i++) {
        // Traverse weights in reverse order (to avoid overwriting values)
        for (int w = maxWeight; w >= weights[i]; w--) {
            dpArray[w] = getMax(dpArray[w], values[i] + dpArray[w - weights[i]]);
        }
    }

    int maxValue = dpArray[maxWeight]; // Store final result
    free(dpArray); // Free allocated memory
    return maxValue;
}

int main() {
    int testCases;
    scanf("%d", &testCases);

    while (testCases--) {
        int numItems, maxWeight;
        scanf("%d %d", &numItems, &maxWeight);

        // Allocate memory for weights and values
        int *weights = (int *)malloc(numItems * sizeof(int));
        int *values = (int *)malloc(numItems * sizeof(int));

        // Read input values
        for (int i = 0; i < numItems; i++) {
            scanf("%d %d", &weights[i], &values[i]);
        }

        // Compute and print the maximum knapsack value
        printf("%d\n", computeKnapsack(maxWeight, weights, values, numItems));

        // Free allocated memory
        free(weights);
        free(values);
    }

    return 0;
}
