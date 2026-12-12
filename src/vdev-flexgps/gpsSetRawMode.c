#include <errno.h>
#include <string.h>
#include <termios.h>
#include "flexgps.h"

int gpsSetRawMode(int fd, int vmin, int vtime)
{
    struct termios t;
    int err;

    if (tcgetattr(fd, &t) != 0) {
        err = errno;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetRawMode: Failed tcgetattr err=%d - %s\n", err, strerror(err));
        return err;
    }
    t.c_cc[VMIN] = vmin;
    t.c_cc[VTIME] = vtime;
    t.c_iflag &= ~0x3502;
    t.c_oflag &= ~4;
    t.c_cflag &= ~3;
    t.c_lflag &= ~0x8a7b;
    t.c_oflag &= ~1;
    if (tcsetattr(fd, TCSANOW, &t) != 0) {
        err = errno;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetRawMode: Failed tcsetattr err=%d - %s\n", err, strerror(err));
        return err;
    }
    return 0;
}
