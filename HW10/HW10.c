#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_NODES 10000
#define TRUE 1
#define FALSE 0

int capacity[MAX_NODES * MAX_NODES]; // Flattened adjacency matrix for residual capacities
int path[MAX_NODES];
char marked[MAX_NODES];
int line[MAX_NODES];

int searchAugmentingPath(int start, int end, int totalNodes)
{
    memset(marked, FALSE, totalNodes * sizeof(char));

    int front = 0, back = 0;
    line[back++] = start;
    marked[start] = TRUE;

    while (front < back)
    {
        int current = line[front++];

        for (int neighbor = 0; neighbor < totalNodes; neighbor++)
        {
            if (!marked[neighbor] && capacity[current * totalNodes + neighbor] > 0)
            {
                path[neighbor] = current;
                marked[neighbor] = TRUE;
                if (neighbor == end)
                    return TRUE;
                line[back++] = neighbor;
            }
        }
    }

    return FALSE;
}

int maxFlow(int start, int end, int totalNodes)
{
    int flow = 0;

    while (searchAugmentingPath(start, end, totalNodes))
    {
        int increment = INT_MAX;

        for (int v = end; v != start; v = path[v])
        {
            int u = path[v];
            int capIndex = u * totalNodes + v;
            if (increment > capacity[capIndex])
                increment = capacity[capIndex];
        }

        for (int v = end; v != start; v = path[v])
        {
            int u = path[v];
            capacity[u * totalNodes + v] -= increment;
            capacity[v * totalNodes + u] += increment;
        }

        flow += increment;
    }

    return flow;
}

int main()
{
    int testCases, leftNodes, rightNodes, edges, totalNodes;
    scanf("%d", &testCases);

    while (testCases--)
    {
        scanf("%d %d %d", &leftNodes, &rightNodes, &edges);
        totalNodes = leftNodes + rightNodes + 2;

        memset(capacity, 0, totalNodes * totalNodes * sizeof(int));

        int source = 0;
        int sink = totalNodes - 1;

        for (int i = 1; i <= leftNodes; i++)
            capacity[source * totalNodes + i] = 1;

        for (int i = 1; i <= rightNodes; i++)
            capacity[(leftNodes + i) * totalNodes + sink] = 1;

        for (int i = 0; i < edges; i++)
        {
            int u, v;
            scanf("%d %d", &u, &v);
            capacity[u * totalNodes + (leftNodes + v)] = 1;
        }

        int result = maxFlow(source, sink, totalNodes);
        printf("%d %c\n", result, (result == leftNodes && result == rightNodes) ? 'Y' : 'N');
    }

    return 0;
}
