#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "runner.h"


static void print_usage(void) {
    printf("Usage: runner -- <command>\n");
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


    pid_t child_pid = fork();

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

    wait(&child_pid);
    printf("Parent Complete\n");
    return 0;
}
