#include <fcntl.h>
#include <sys/mman.h>
#include "dev-nvram.h"

int fill_guard(void)
{
    int fd;
    char *p;
    unsigned i;

    fd = shm_open("/dev/nvram/.guard", O_RDWR, 0777);
    if (fd == -1)
        return -1;
    p = mmap(0, guard_size, PROT_WRITE | PROT_NOCACHE, MAP_SHARED, fd, 0);
    if (p == MAP_FAILED)
        return -1;
    for (i = 0; i < guard_size; i++)
        *p++ = i;
    return munmap(p, guard_size);
}
