/* asmtree-cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "graph.h"

#define IOM_NOCREATE 0x01
#define IOM_NOREGISTER 0x02
#define IOM_WRONLY 0x04

int iom_open(const char *path, int flags)
{
    int fd, fdflags, oflag, err;

    oflag = (flags & IOM_WRONLY) ? 1 : 2;
    if (!(flags & IOM_NOCREATE))
        oflag |= 0x500;
    if ((fd = open(path, oflag, 0626)) < 0)
        return -1;
    if ((fdflags = fcntl(fd, 1)) >= 0 && fcntl(fd, 2, fdflags | 1) >= 0
        && ((flags & IOM_NOREGISTER) || iom_devctl_int(fd, DCMD_IOM_REGISTER, 1) >= 0))
        return fd;
    err = errno;
    if (!(flags & IOM_NOCREATE))
        unlink(path);
    close(fd);
    errno = err;
    return -1;
}

int iom_control_open(const char *name, int flags)
{
    char path[1024];
    int n;

    if (*name != '/') {
        if ((n = snprintf(path, sizeof(path), "/dev/io-media/controls/%s", name)) < 0)
            return -1;
        if (n > sizeof(path) - 1) {
            errno = ENAMETOOLONG;
            return -1;
        }
        name = path;
    }
    return iom_open(name, flags | IOM_NOCREATE | IOM_NOREGISTER);
}

static const char graphdir[] = "/dev/io-media/graphs/";

int iom_graph_open(const char *dir, const char *name, int flags)
{
    char path[1024];
    int n;

    if (*dir == '/')
        n = snprintf(path, sizeof(path), "%s/%s", dir, name);
    else
        n = snprintf(path, sizeof(path), "%s%s/%s", graphdir, dir, name);
    if (n < 0)
        return -1;
    if (n > sizeof(path) - 1) {
        errno = ENAMETOOLONG;
        return -1;
    }
    return iom_open(path, flags);
}

int iom_graph_close(int fd)
{
    return close(fd);
}

int iom_control_close(int fd)
{
    return close(fd);
}

int iom_graph_info(int fd, void *info)
{
    return iom_devctl_data(fd, DCMD_IOM_INFO, info, 16);
}
