#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

// Macro to print real, effective, and saved user IDs
#define PRINT_UIDS(tag) do { \
    uid_t ruid, euid, suid; \
    if (getresuid(&ruid, &euid, &suid) == -1) { \
        perror("getresuid failed"); \
        exit(EXIT_FAILURE); \
    } \
    printf("%s: RUID=%d, EUID=%d, SUID=%d\n", tag, ruid, euid, suid); \
} while (0)

int main() {
    PRINT_UIDS("t0: Running with root privileges");

    // Temporarily drop privileges
    if (seteuid(getuid()) == -1) {
        perror("seteuid failed");
        exit(EXIT_FAILURE);
    }
    PRINT_UIDS("t1: Dropped privileges temporarily");

    // Restore privileges
    if (seteuid(0) == -1) {
        perror("seteuid failed");
        exit(EXIT_FAILURE);
    }
    PRINT_UIDS("t2: Restored privileges");

    // Drop privileges again
    if (seteuid(getuid()) == -1) {
        perror("seteuid failed");
        exit(EXIT_FAILURE);
    }
    PRINT_UIDS("t3: Dropped privileges again");

    // Permanently drop privileges
    printf("t4: Permanently dropping privileges...\n");
    if (setresuid(getuid(), getuid(), getuid()) == -1) {
        perror("setresuid failed");
        exit(EXIT_FAILURE);
    }
    PRINT_UIDS("t4: After permanent drop");

    // Attempt to restore privileges
    printf("t5: Attempting to restore privileges...\n");
    if (seteuid(0) == -1) {
        perror("t5: Failed to restore privileges");
    } else {
        PRINT_UIDS("t5: Restored privileges (unexpected)");
    }

    return EXIT_SUCCESS;
}
