// Lab 3 Part 2: cat scores | grep <arg> | sort
// P1 (parent) runs cat, P2 (child) runs grep, P3 (grandchild) runs sort.
// pipe1 connects cat -> grep, pipe2 connects grep -> sort.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <grep argument>\n", argv[0]);
        return 1;
    }

    int pipe1[2];  // cat -> grep
    int pipe2[2];  // grep -> sort

    if (pipe(pipe1) == -1) {
        fprintf(stderr, "Pipe Failed\n");
        return 1;
    }

    pid_t p1 = fork();
    if (p1 < 0) {
        fprintf(stderr, "fork Failed\n");
        return 1;
    }

    if (p1 == 0) {
        // child (P2): will run grep, and spawn sort
        if (pipe(pipe2) == -1) {
            fprintf(stderr, "Pipe Failed\n");
            exit(1);
        }

        pid_t p2 = fork();
        if (p2 < 0) {
            fprintf(stderr, "fork Failed\n");
            exit(1);
        }

        if (p2 == 0) {
            // grandchild (P3): sort reads from pipe2
            close(pipe1[0]);
            close(pipe1[1]);
            close(pipe2[1]);
            dup2(pipe2[0], STDIN_FILENO);
            close(pipe2[0]);
            execlp("sort", "sort", (char *)NULL);
            perror("execlp sort");
            exit(1);
        } else {
            // child (P2): grep reads from pipe1, writes to pipe2
            close(pipe1[1]);
            close(pipe2[0]);
            dup2(pipe1[0], STDIN_FILENO);
            close(pipe1[0]);
            dup2(pipe2[1], STDOUT_FILENO);
            close(pipe2[1]);
            execlp("grep", "grep", argv[1], (char *)NULL);
            perror("execlp grep");
            exit(1);
        }
    } else {
        // parent (P1): cat writes into pipe1
        close(pipe1[0]);
        dup2(pipe1[1], STDOUT_FILENO);
        close(pipe1[1]);
        execlp("cat", "cat", "scores", (char *)NULL);
        perror("execlp cat");
        exit(1);
    }

    return 0;
}
