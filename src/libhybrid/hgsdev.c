#include "hgsdata.h"

int hgResourceReadOnce(int a, char *buf, int *out, int n)
{
    int info;
    int fd;
    int r;
    unsigned i;

    fd = open(hgsDevPath, 0x2002, 0x1b6);
    if (fd != -1) {
        info = 0;
        if (buf != 0) {
            for (i = 0; i < 4; i++)
                buf[i] = ((char *)&a)[i];
            r = devctl(fd, 0xfffc0501, buf, n, &info);
            *out = info;
        } else {
            *out = 0;
            r = -1;
        }
        close(fd);
    } else {
        *out = 0;
        r = -1;
    }
    return r;
}

int hgResourceSizeOnce(int a, int *out)
{
    int info;
    int fd;
    int r;

    fd = open(hgsDevPath, 0x2002, 0x1b6);
    if (fd != -1) {
        info = 0;
        r = devctl(fd, 0xfffc0505, &a, 4, &info);
        if (r == 0)
            *out = a;
        else
            *out = 0;
        close(fd);
    } else {
        *out = 0;
        r = -1;
    }
    return r;
}

int hgResourceRead(int a, char *buf, int *out, int n)
{
    int info;
    int r;
    unsigned i;

    if (hgsDevFd != -1 || (hgsDevFd = open(hgsDevPath, 0x2002, 0x1b6)) != -1) {
        info = 0;
        if (buf != 0) {
            for (i = 0; i < 4; i++)
                buf[i] = ((char *)&a)[i];
            r = devctl(hgsDevFd, 0xfffc0501, buf, n, &info);
            *out = info;
        } else {
            *out = 0;
            r = -1;
        }
    } else {
        r = -1;
        *out = 0;
    }
    return r;
}

int hgResourceSize(int a, int *out)
{
    int info;
    int r;

    if (hgsDevFd == -1)
        hgsDevFd = open(hgsDevPath, 0x2002, 0x1b6);
    if (hgsDevFd != -1) {
        info = 0;
        r = devctl(hgsDevFd, 0xfffc0505, &a, 4, &info);
        if (r == 0)
            *out = a;
        else
            *out = 0;
    } else {
        *out = 0;
        r = -1;
    }
    return r;
}
