#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

pid_t parent_pid;
int sum = 0;

void handle_sigtstp(int sig) {
    (void)sig;
    printf("Child: SIGTSTP received. Sending sum to parent.\n");
    kill(parent_pid, SIGUSR1);  // Notify parent
}

void handle_sigusr2(int sig) {
    (void)sig;
    sum += 10;
    printf("Child: Received SIGUSR2 from Parent (%d). Current sum = %d\n", parent_pid, sum);
}

void handle_sigterm(int sig) {
    (void)sig;
    printf("Child: Received SIGTERM, exiting...\n");
    exit(0);
}

int main() {
    parent_pid = getppid();

    struct sigaction sa_tstp, sa_usr2, sa_term;

    // Handle SIGTSTP
    sa_tstp.sa_handler = handle_sigtstp;
    sigemptyset(&sa_tstp.sa_mask);
    sa_tstp.sa_flags = SA_RESTART;
    sigaction(SIGTSTP, &sa_tstp, NULL);

    // Handle SIGUSR2
    sa_usr2.sa_handler = handle_sigusr2;
    sigemptyset(&sa_usr2.sa_mask);
    sa_usr2.sa_flags = SA_RESTART;
    sigaction(SIGUSR2, &sa_usr2, NULL);

    // Handle SIGTERM (for cleanup)
    sa_term.sa_handler = handle_sigterm;
    sigemptyset(&sa_term.sa_mask);
    sa_term.sa_flags = SA_RESTART;
    sigaction(SIGTERM, &sa_term, NULL);

    printf("Child: Running... Use 'kill -SIGTSTP %d' to interrupt me.\n", getpid());

    while (1) {
        printf("Child: Running... Use 'kill -SIGTSTP %d' to interrupt me.\n", getpid());
        sleep(2);  // Prevents a CPU-hogging infinite loop
    }

    return 0;
}
