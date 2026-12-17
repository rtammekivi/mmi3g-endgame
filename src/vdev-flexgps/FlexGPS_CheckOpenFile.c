#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "flexgps.h"

int FlexGPS_CheckOpenFile(const char *name, const char *desc, off_t *pSize)
{
    int fd;

    if (pSize == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_CheckOpenFile pFileSize initialise with null\n");
        return -1;
    }
    fd = open(name, O_RDONLY);
    if (fd == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR (0x%X -> %s) open mit %s = %s\n", errno, strerror(errno),
                  desc, name);
        return -1;
    }
    if ((*pSize = lseek(fd, 0, SEEK_END)) == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR (0x%X -> %s) lseek(End) mit %s (fd = %d) = %s\n", errno,
                  strerror(errno), desc, fd, name);
        return -2;
    }
    if (lseek(fd, 0, SEEK_SET) == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Update $ERR (0x%X -> %s) lseek(Anf) mit %s (fd = %d) = %s\n", errno,
                  strerror(errno), desc, fd, name);
        return -2;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS Update lseek mit %s = %s -> %d Bytes\n", desc, name, *pSize);
    return fd;
}
