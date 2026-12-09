#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "runner.h"


int main(const int argc, char *argv[]) {
    if (argc < 3 || strcmp(argv[1], "--") != 0) {
        printf("Usage: runner -- <command>\n");
        exit(1);
    }


    char *program_name = parse_program_name(argv[2]);
    // Remove program name and '--' from args count and add one since array must end in null for exec
    char **args = calloc((argc - 2) + 1, sizeof(char *));
    args[0] = program_name;

    for (int i = 0; i < argc - 3; i++) {
        args[i + 1] = argv[i + 3];
    }

    pid_t child_pid = fork();

    // pid 0 is the child
    if (!child_pid) {
        printf("%s\n", program_name);
        const int ret = execvp(program_name, args);
        if (ret == -1) {
            printf("Failed to exec\n");
            perror("execv");
            exit(1);
        }
    } else if (child_pid == -1) {
        printf("child process failed\n");
        perror("fork");
    }

    wait(&child_pid);
    printf("Parent Complete\n");
    return 0;
}
