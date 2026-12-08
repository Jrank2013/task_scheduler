#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>



int main(const int argc, char *argv[]) {

    if (argc < 3 || !strcmp(argv[1], "--")) {
        printf("Usage: runner -- <command>\n");
        exit(1);
    }


    pid_t child_pid = fork();

    // pid 0 is the child
    if (!child_pid) {
        // printf("ChildProcess\n");
        char *args[] = {"", NULL};
        printf("%s\n", argv[2]);
        const int ret = execv(argv[2], args);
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
