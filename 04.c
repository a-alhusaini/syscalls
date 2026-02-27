#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <stdlib.h>
#include <fcntl.h>

int main(void)
{
    // fork duplicates file descriptors. This code means that each process has its own seperate
    // instance of the file descriptor. However, the internal state of the global file table
    // leads to both descriptors sharing the same internal pointer. To understand this.
    // compile the code and look at the output. Then do it again, but swap the two lines below this comment
    int fd = open("fork.txt", O_CREAT | O_RDWR, 0600);
    pid_t pid = fork();

    pwrite(fd, "hello fork!", sizeof("Hello fork!"), 0);
    switch (pid)

    {
    case 0:
        printf("CHILD: seeking in fd\n");
        lseek(fd, 6, SEEK_SET);

        printf("CHILD: closing fd...!\n");
        close(fd);
        exit(0);
        break;
    case -1:
        printf("error");
        exit(1);
    default:
        printf("PARENT: process parent\n");
        printf("PARENT: waiting\n");
        int status;
        wait(&status);
        printf("PARENT: child done.. reading fd...\n");

        char chars[8];
        read(fd, chars, 7);
        chars[7] = '\0';

        printf("PARENT: chars read after child closed fd: \n");
        printf("PARENT: %s\n", chars);
        break;
    }
    return 0;
}