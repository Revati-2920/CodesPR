#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    int fd[2];
    pid_t pid;

    char message[] = "Hello Child Process!";
    char buffer[100];

    // Create unnamed pipe
    if (pipe(fd) == -1)
    {
        perror("Pipe creation failed");
        return 1;
    }

    // Create child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }

    // Parent Process
    if (pid > 0)
    {
        close(fd[0]);

        write(fd[1], message, strlen(message) + 1);

        printf("Parent: Message sent successfully.\n");

        close(fd[1]);

        wait(NULL);
    }

    // Child Process
    else if (pid == 0)
    {
        close(fd[1]);

        read(fd[0], buffer, sizeof(buffer));

        printf("Child: Received message: %s\n", buffer);

        close(fd[0]);

        exit(0);
    }

    return 0;
}

/*
#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int fd[2];

    char write_msg[] = "Hello from parent via Pipe";
    char read_msg[100];

    // Create pipe
    pipe(fd);

    // Create child process
    if (fork() == 0)
    {
        // Child process
        close(fd[1]);

        // Read message from pipe
        read(fd[0], read_msg, sizeof(read_msg));

        printf("Child received: %s\n", read_msg);

        close(fd[0]);
    }
    else
    {
        // Parent process
        close(fd[0]);

        // Write message into pipe
        write(fd[1], write_msg, strlen(write_msg) + 1);

        close(fd[1]);
    }

    return 0;
}
*/
