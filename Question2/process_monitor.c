#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define CHILDREN 3

int main() {
    pid_t pid[CHILDREN];

    for (int i = 0; i < CHILDREN; i++) {

        pid[i] = fork();

        if (pid[i] < 0) {
            perror("Fork Failed");
            exit(1);
        }

        if (pid[i] == 0) {

            printf("Child %d started. PID = %d\n", i + 1, getpid());

            if (i == 1) {
                printf("Child %d is simulating an unresponsive process...\n", i + 1);

                while (1)
                    sleep(1);
            }

            sleep(2);

            printf("Child %d completed successfully.\n", i + 1);

            exit(0);
        }
    }

    sleep(5);

    printf("\nParent checking child processes...\n");

    kill(pid[1], SIGTERM);

    printf("SIGTERM sent to Child 2.\n");

    sleep(2);

    if (waitpid(pid[1], NULL, WNOHANG) == 0) {

        printf("Child 2 did not terminate. Sending SIGKILL...\n");

        kill(pid[1], SIGKILL);
    }

    for (int i = 0; i < CHILDREN; i++) {

        waitpid(pid[i], NULL, 0);
    }

    printf("\nAll child processes finished.\n");
    printf("Zombie processes successfully prevented.\n");

    return 0;
}