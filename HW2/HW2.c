#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 21
#define MAX_NEIGHBORS 100
#define MAX_LINE_LENGTH 1000

// Structure to store a node and its neighbors
typedef struct {
    char name[MAX_NAME_LENGTH];
    char neighbors[MAX_NEIGHBORS][MAX_NAME_LENGTH];
    int num_neighbors;
} Node;

// Structure to represent the graph
typedef struct {
    Node nodes[MAX_NODES];
    int n;
} Graph;

// Find index of a node by name
int find_node(Graph* g, const char* name) {
    for (int i = 0; i < g->n; i++) {
        if (strcmp(g->nodes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void dfs(Graph* g, int current, int* visited, int* is_first) {
    if (visited[current]) return;
    
    // Print current node (with space if not first)
    if (*is_first) {
        printf("%s", g->nodes[current].name);
        *is_first = 0;
    } else {
        printf(" %s", g->nodes[current].name);
    }
    
    visited[current] = 1;
    
    // Visit all neighbors in the order they appear in input
    Node* node = &g->nodes[current];
    for (int i = 0; i < node->num_neighbors; i++) {
        int next = find_node(g, node->neighbors[i]);
        if (next != -1 && !visited[next]) {
            dfs(g, next, visited, is_first);
        }
    }
}

void process_case() {
    int n;
    scanf("%d\n", &n);
    
    // Initialize graph
    Graph g;
    g.n = n;
    
    // Read each line
    char line[MAX_LINE_LENGTH];
    for (int i = 0; i < n; i++) {
        fgets(line, MAX_LINE_LENGTH, stdin);
        line[strcspn(line, "\n")] = 0;  // Remove newline
        
        // Split line into tokens
        char* token = strtok(line, " ");
        
        // First token is node name
        strcpy(g.nodes[i].name, token);
        g.nodes[i].num_neighbors = 0;
        
        // Remaining tokens are neighbors
        while ((token = strtok(NULL, " ")) != NULL) {
            strcpy(g.nodes[i].neighbors[g.nodes[i].num_neighbors], token);
            g.nodes[i].num_neighbors++;
        }
    }
    
    // Perform DFS starting from first node
    int visited[MAX_NODES] = {0};
    int is_first = 1;
    
    // Start with node 0
    dfs(&g, 0, visited, &is_first);
    
    // Check for unvisited nodes and visit them in order
    for (int i = 0; i < g.n; i++) {
        if (!visited[i]) {
            dfs(&g, i, visited, &is_first);
        }
    }
    
    printf("\n");
}

int main() {
    int t;
    scanf("%d", &t);
    
    for (int i = 0; i < t; i++) {
        process_case();
    }
    
    return 0;
}