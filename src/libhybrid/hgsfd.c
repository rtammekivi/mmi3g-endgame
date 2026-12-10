#include "hgsdata.h"

int hgsOpen(const char *path)
{
    int fd = -1;

    if (path != 0) {
        do {
            fd = open(path, 0x2002);
            if (fd >= 0)
                break;
        } while (*__get_errno_ptr() == 4);
    }
    return fd;
}

int hgsClose(int fd)
{
    int e;

    for (;;) {
        if (close(fd) >= 0)
            return 1;
        e = *__get_errno_ptr();
        if (e != 4)
            break;
    }
    if (e == 89)
        goto ok;
    if (e != 0)
        return 0;
ok:
    return 1;
}
