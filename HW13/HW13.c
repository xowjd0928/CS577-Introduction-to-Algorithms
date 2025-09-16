#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_VARS 1000
#define MAX_CLAUSES 10000
#define MAX_TRIES 1000

typedef struct {
    int x, y, z;
} Clause;

int n, m;
Clause clauses[MAX_CLAUSES];
int assignment[MAX_VARS + 1];  // index 1-based

// Evaluate how many clauses are satisfied
int evaluate() {
    int satisfied = 0;
    for (int i = 0; i < m; i++) {
        int a = clauses[i].x;
        int b = clauses[i].y;
        int c = clauses[i].z;
        int val_a = (a > 0) ? assignment[a] : -assignment[-a];
        int val_b = (b > 0) ? assignment[b] : -assignment[-b];
        int val_c = (c > 0) ? assignment[c] : -assignment[-c];
        if (val_a == 1 || val_b == 1 || val_c == 1) {
            satisfied++;
        }
    }
    return satisfied;
}

// Generate a random assignment of ±1
void random_assignment() {
    for (int i = 1; i <= n; i++) {
        assignment[i] = (rand() % 2 == 0) ? 1 : -1;
    }
}

int main() {
    srand(time(0));  // Seed the RNG

    scanf("%d", &n);
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d", &clauses[i].x, &clauses[i].y, &clauses[i].z);
    }

    int threshold = (7 * m) / 8;  // floor(7/8 * m)
    for (int tries = 0; tries < MAX_TRIES; tries++) {
        random_assignment();
        int sat = evaluate();
        if (sat >= threshold) {
            for (int i = 1; i <= n; i++) {
                printf("%d ", assignment[i]);
            }
            printf("\n");
            return 0;
        }
    }

    // Fallback: output best effort if all MAX_TRIES failed (very unlikely)
    for (int i = 1; i <= n; i++) {
        printf("%d ", assignment[i]);
    }
    printf("\n");
    return 0;
}
