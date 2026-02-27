// an introduction to syscalls

#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdio.h>

int main(void)
{
    int fd = open("hello.txt", O_CREAT | O_RDWR, S_IWUSR | S_IRUSR);

    if (fd < 0)
    {
        perror("Failed to create hello.txt\n");
        return 1;
    }

    // the read/write syscalls move an internal pointer forward/backwards
    // I find this implicit behaviour to be hazardous to the comprehension
    // of program flow.
    int bytes = write(fd, "Hello world!\n", sizeof("Hello world!"));
    if (bytes == -1)
    {
        perror("failed to write to hello.txt\n");
        return 1;
    }

    // we want to read what we wrote so we need to move
    // the internal pointer to the start of the file
    lseek(fd, 0, SEEK_SET);

    char chars[4];
    // note that the internal pointer has moved forward again
    bytes = read(fd, chars, 4);

    if (bytes == -1)
    {
        perror("Failed to read 4 bytes from hello.txt\n");
        return 1;
    }
    printf("bytes read: %d\n", bytes);

    // always compile with all the sanitizers enabled.
    // this is a silent error otherwise
    printf("output: %s\n", chars);

    close(fd);

    return 0;
}