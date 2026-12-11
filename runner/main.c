#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "runner.h"


static void print_usage(void) {
    printf("Usage: runner -- <command>\n");
}

static void log_result(const int *result) {
    const int status = WEXITSTATUS(result);
    if (WIFEXITED(result)) {
        printf("Child completed normally with status %d\n", status);
    } else if (WIFSIGNALED(result)) {
        const int _signal = WTERMSIG(result);
        printf("Child exited due to signal: %d\n", _signal);
        if (WCOREDUMP(result)) {
            printf("Core dump available");
        }
    } else {
        printf("Child completed with unknown status");
    }
}

int main(const int argc, char *argv[]) {
    if (argc - 2 <= 0) {
        print_usage();
        exit(1);
    }

    if (strcmp(*(++argv), "--") != 0) {
        print_usage();
        exit(1);
    }

    const char *executable = *++argv;

    char *args[100];
    args[0] = parse_program_name(executable);

    char **iter = args;
    while ((*++iter = *++argv) != NULL) {
    }

    const pid_t child_pid = fork();

    // pid 0 is the child
    if (!child_pid) {
        const int ret = execvp(executable, args);
        if (ret == -1) {
            printf("Failed to exec\n");
            perror("execv");
            exit(1);
        }
    } else if (child_pid == -1) {
        perror("child process failed\n");
    }

    int *result = NULL;
    waitpid(child_pid, result, 0);
    log_result(result);
    return 0;
}
