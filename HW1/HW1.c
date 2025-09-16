#include <stdio.h>

int main() {
    int num_lines;

    // Read the number of input lines
    if (scanf("%d", &num_lines) != 1) {
        fprintf(stderr, "Error reading the number of lines.\n");
        return 1;
    }

    // Consume the newline character left after reading the integer
    getchar();

    for (int i = 0; i < num_lines; i++) {
        char line[128];
        if (fgets(line, sizeof(line), stdin)) {
            // Remove the newline character if present
            char *newline = strchr(line, '\n');
            if (newline) {
                *newline = '\0';
            }
            printf("Hello, %s!\n", line);
        } else {
            fprintf(stderr, "Error reading input.\n");
            return 1;
        }
    }

    return 0;
}