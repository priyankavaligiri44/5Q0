#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

int main()
{
    pid_t pid;
    int status, fd;
    struct stat st;
    DIR *dir;
    struct dirent *entry;

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0)
    {
        printf("Child PID: %d\n", getpid());
        execlp("ls", "ls", NULL);
        perror("exec failed");
        exit(1);
    }
    else
    {
        printf("Parent PID: %d\n", getpid());

        wait(&status);
        printf("Child process completed.\n");

        fd = open("test.txt", O_CREAT | O_WRONLY, 0644);
        close(fd);

        if (stat("test.txt", &st) == 0)
            printf("File size: %ld bytes\n", (long)st.st_size);

        dir = opendir(".");
        if (dir != NULL)
        {
            printf("Directory files:\n");
            while ((entry = readdir(dir)) != NULL)
                printf("%s\n", entry->d_name);

            closedir(dir);
        }
    }

    exit(0);
}