/* asmtree-cflags: -gcc=2.95 -O1 -fno-delayed-branch */
#include "graph.h"

int iom_devctl_iov(int fd, int dcmd, int parts, const iov_t *iov)
{
    int sparts = 0;
    int rparts = 0;
    int err;

    if (dcmd & 0x40000000)
        rparts = parts;
    if (dcmd & 0x80000000)
        sparts = parts;
    if ((err = devctlv(fd, dcmd, sparts, rparts, iov, iov, 0)) == 0)
        return 0;
    errno = err;
    return -1;
}

int iom_devctl_int(int fd, int dcmd, int value)
{
    int err;

    if ((err = devctl(fd, dcmd, &value, sizeof(value), 0)) == 0)
        return 0;
    errno = err;
    return -1;
}

int iom_devctl_none(int fd, int dcmd)
{
    int err;

    if ((err = devctl(fd, dcmd, 0, 0, 0)) == 0)
        return 0;
    errno = err;
    return -1;
}

int iom_devctl_data(int fd, int dcmd, void *data, unsigned size)
{
    int err;

    if ((err = devctl(fd, dcmd, data, size, 0)) == 0)
        return 0;
    errno = err;
    return -1;
}

int iom_devctl_sendrecv(int fd, int dcmd, const void *send, unsigned slen, void *recv, unsigned rlen)
{
    iov_t siov;
    iov_t riov;
    int err;

    SETIOV(&siov, send, slen);
    SETIOV(&riov, recv, rlen);
    if ((err = devctlv(fd, dcmd, 1, 1, &siov, &riov, 0)) == 0)
        return 0;
    errno = err;
    return -1;
}
