#include "ipc.h"
#include "unistd.h"

#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

// https://www.man7.org/linux/man-pages/man3/shm_open.3.html
// https://www.geeksforgeeks.org/posix-shared-memory-api/
// https://chmod-calculator.com/

int create_shared(Shared *shared) {
    int fd = shm_open(MEM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd < 0) {
        fprintf(stderr, "error: failed to shmmmopen\n");
        return -1;
    }

    if (ftruncate(fd, MEM_SIZE)) {
        fprintf(stderr, "error: failed to ftruncate\n");
        close(fd);
        return -1;
    }

    void *mem = mmap(NULL, MEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (mem == MAP_FAILED) {
        fprintf(stderr, "error: mmap shared\n");
        close(fd);
        return -1;
    }

    memcpy(mem, shared, MEM_SIZE);

    return fd;
}

int update_shared(int fd, Shared *shared) {
    void *mem = mmap(NULL, MEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (mem == MAP_FAILED) {
        fprintf(stderr, "error: munmap shared\n");
        return -1;
    }

    shared->ver++;

    memcpy(mem, shared, MEM_SIZE);

    if (munmap(mem, MEM_SIZE) != 0) {
        fprintf(stderr, "error: munmap shared\n");
        return -1;
    }

    return 0;
}

int terminate_shared(int fd) {
    close(fd);
    return shm_unlink(MEM_NAME);
}
