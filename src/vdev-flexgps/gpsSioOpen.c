#include <devctl.h>
#include <stdarg.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <sys/dcmd_chr.h>
#include "flexgps.h"
#include "hblog.h"

int gpsSioOpen(const char *name)
{
    struct _ttyinfo info = { 0 };
    int fd;
    int ret;

    if (name == NULL) {
        hb_error("vdev-flexpgs: Error unable to open Gps sio - invalid path name %s", name);
        return -1;
    }
    if (access(name, F_OK) != 0) {
        hb_error("vdev-flexpgs: Error unable to open Gps sio - device %s not exist", name);
        return -1;
    }
    fd = open(name, O_RDWR, 0);
    if (fd == -1 || fd == 0) {
        hb_error("vdev-flexpgs: Error Unable to open Gps serial port %s", name);
        return -1;
    }
    ret = devctl(fd, DCMD_CHR_TTYINFO, &info, sizeof(info), NULL);
    if (ret == 0) {
        if (info.opencount > 1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "vdev-flexpgs: $ERR Gps sio %s in use - %d clients connected\n",
                      info.ttyname, info.opencount);
            return -1;
        }
    } else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "vdev-flexpgs: $ERR on devctl DCMD_CHR_TTYINFO: %s\n", strerror(ret));
    }
    if (isatty(fd) == 0) {
        hb_error("vdev-flexpgs: Error gpsFd = %d is not associated with a terminal", fd);
        return -1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: gpsFd = %d is associated with a terminal\n", fd);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: Gps sio open on %s - GPS_SIO_Fd = %d\n", name, fd);
    return fd;
}
