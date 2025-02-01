#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    (void)argc; // Suppress unused parameter warning

    void *ptr = malloc(1024);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }
    free(ptr);

    printf("%s: Success!\n", argv[0]);
    return 0;
}
