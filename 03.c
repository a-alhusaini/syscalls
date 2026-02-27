// the joys of mmap
// mmap allows memory mapping. Which means mapping a resource
// into memory. Said resource is usually a file. The syscall also works anonymously
// in which case it reserves a chunk of ram at the size of the pagesize. A fascinating
// system call. And the way all heap memory is reserved on a computer. Below is essentially
// malloc with extra steps.

#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int64_t pagesize;

int main(void)
{
    pagesize = sysconf(_SC_PAGESIZE);

    char *mem = mmap(NULL, pagesize, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
    memset(mem, 'v', pagesize);

    mem[0] = 'A';
    char str[4];
    strncpy(str, mem, 4);

    printf("%s\n", str);

    return 0;
}