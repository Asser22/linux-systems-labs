#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

pid_t child_pid;

void handle_sigusr1(int sig) {
    (void)sig;
    printf("Parent: Received SIGUSR1 from Child (PID: %d)\n", child_pid);
    kill(child_pid, SIGUSR2); // Respond to child
}

void handle_sigchld(int sig) {
    (void)sig;
    int status;
    waitpid(child_pid, &status, 0);
    printf("Parent: Child (PID: %d) has terminated with status %d. Exiting.\n", child_pid, status);
    exit(0);
}

int main() {
    struct sigaction sa_usr1, sa_chld;

    // Handle SIGUSR1 (child sends sum)
    sa_usr1.sa_handler = handle_sigusr1;
    sigemptyset(&sa_usr1.sa_mask);
    sa_usr1.sa_flags = SA_RESTART;
    sigaction(SIGUSR1, &sa_usr1, NULL);

    // Handle SIGCHLD (child terminates)
    sa_chld.sa_handler = handle_sigchld;
    sigemptyset(&sa_chld.sa_mask);
    sa_chld.sa_flags = SA_RESTART;
    sigaction(SIGCHLD, &sa_chld, NULL);

    child_pid = fork();

    if (child_pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (child_pid == 0) {
        // Child process runs child executable
        execl("./child", "child", NULL);
        perror("execl failed");
        exit(1);
    }

    printf("Parent: fork-exec successful. Child pid (%d)\n", child_pid);

    // Parent working in a loop
    while (1) {
        printf("Parent: Working...\n");
        sleep(2);
    }

    return 0;
}
