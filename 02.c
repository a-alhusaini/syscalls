// same as 01 but safer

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

    ssize_t bytes = pwrite(fd, "Hello world!\n", sizeof("Hello world!"), 0);
    if (bytes == -1)
    {
        perror("failed to write to hello.txt\n");
        return 1;
    }

    char chars[5];
    chars[4] = '\0';

    bytes = pread(fd, chars, 4, 0);

    if (bytes == -1)
    {
        perror("Failed to read 4 bytes from hello.txt\n");
        return 1;
    }
    printf("bytes read: %zd\n", bytes);

    printf("output: %s\n", chars);

    close(fd);

    return 0;
}
