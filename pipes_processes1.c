cat > pipes_processes1.c << 'EOF'
// Lab 3 Part 1: two-way pipes between parent (P1) and child (P2)
// P1 sends input to P2 on pipe 1. P2 adds "howard.edu", prints, asks for a
// second input, appends it, and sends it back on pipe 2. P1 adds
// "gobison.org" and prints the final string.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define INPUT_SIZE 100
#define BUF_SIZE 300

int main()
{
    int fd1[2];  // parent -> child
    int fd2[2];  // child -> parent
    char fixed_str1[] = "howard.edu";
    char fixed_str2[] = "gobison.org";
    char input_str[INPUT_SIZE];
    char received[BUF_SIZE];
    ssize_t n;

    if (pipe(fd1) == -1 || pipe(fd2) == -1) {
        fprintf(stderr, "Pipe Failed\n");
        return 1;
    }

    printf("Input : ");
    fflush(stdout);
    if (scanf("%99s", input_str) != 1) {
        fprintf(stderr, "Error: could not read input\n");
        return 1;
    }

    pid_t p = fork();
    if (p < 0) {
        fprintf(stderr, "fork Failed\n");
        return 1;
    }

    if (p > 0) {
        // parent (P1)
        close(fd1[0]);
        close(fd2[1]);
        write(fd1[1], input_str, strlen(input_str) + 1);
        close(fd1[1]);

        n = read(fd2[0], received, sizeof(received) - 1);
        close(fd2[0]);
        if (n <= 0) {
            fprintf(stderr, "Error: nothing received from child\n");
            wait(NULL);
            return 1;
        }
        received[n] = '\0';

        strncat(received, fixed_str2, sizeof(received) - strlen(received) - 1);
        printf("Output : %s\n", received);
        wait(NULL);
    } else {
        // child (P2)
        char second[INPUT_SIZE];
        close(fd1[1]);
        close(fd2[0]);

        n = read(fd1[0], received, sizeof(received) - 1);
        close(fd1[0]);
        if (n <= 0) {
            fprintf(stderr, "Error: nothing received from parent\n");
            close(fd2[1]);
            exit(1);
        }
        received[n] = '\0';

        strncat(received, fixed_str1, sizeof(received) - strlen(received) - 1);
        printf("Output : %s\n", received);

        printf("Input : ");
        fflush(stdout);
        if (scanf("%99s", second) != 1) {
            fprintf(stderr, "Error: could not read second input\n");
            close(fd2[1]);
            exit(1);
        }

        strncat(received, second, sizeof(received) - strlen(received) - 1);
        write(fd2[1], received, strlen(received) + 1);
        close(fd2[1]);
        exit(0);
    }

    return 0;
}
EOF