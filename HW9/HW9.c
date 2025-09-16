#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 100

int capacity[MAX_VERTICES][MAX_VERTICES];       // Original graph capacities
int residual[MAX_VERTICES][MAX_VERTICES];       // Residual capacity graph
int predecessor[MAX_VERTICES];                  // For path tracking
int marked[MAX_VERTICES];                       // Visited array

// Breadth-First Search to find augmenting path
int findPath(int source, int sink)
{
    memset(marked, 0, sizeof(marked));
    memset(predecessor, -1, sizeof(predecessor));

    int queue[MAX_VERTICES];
    int front = 0, back = 0;

    queue[back++] = source;
    marked[source] = 1;

    while (front < back)
    {
        int current = queue[front++];
        for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++)
        {
            if (!marked[neighbor] && residual[current][neighbor] > 0)
            {
                queue[back++] = neighbor;
                predecessor[neighbor] = current;
                marked[neighbor] = 1;
            }
        }
    }

    return marked[sink];
}

// Edmonds-Karp variation of Ford-Fulkerson to compute max flow
int computeMaxFlow(int source, int sink)
{
    int totalFlow = 0;

    // Initialize residual graph
    for (int i = 0; i < MAX_VERTICES; i++)
        for (int j = 0; j < MAX_VERTICES; j++)
            residual[i][j] = capacity[i][j];

    while (findPath(source, sink))
    {
        int flow = INT_MAX;

        for (int v = sink; v != source; v = predecessor[v])
        {
            int u = predecessor[v];
            if (residual[u][v] < flow)
                flow = residual[u][v];
        }

        for (int v = sink; v != source; v = predecessor[v])
        {
            int u = predecessor[v];
            residual[u][v] -= flow;
            residual[v][u] += flow;
        }

        totalFlow += flow;
    }

    return totalFlow;
}

int main()
{
    int testCases;
    scanf("%d", &testCases);

    while (testCases--)
    {
        int nodeCount, edgeCount;
        scanf("%d %d", &nodeCount, &edgeCount);

        memset(capacity, 0, sizeof(capacity));

        for (int i = 0; i < edgeCount; i++)
        {
            int from, to, cap;
            scanf("%d %d %d", &from, &to, &cap);
            capacity[from - 1][to - 1] += cap;  // Using 0-based indexing and allowing multiple edges
        }

        int maxFlow = computeMaxFlow(0, nodeCount - 1);
        printf("%d\n", maxFlow);
    }

    return 0;
}

