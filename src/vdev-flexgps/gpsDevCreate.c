#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <termios.h>
#include "flexgps.h"

int gpsSetBaudrate(int fd, int dbgfd, speed_t baud, char parity);
int gpsSetRawMode(int fd, int vmin, int vtime);

int gpsDevCreate(int fd, int dbgfd)
{
    struct termios t;
    int br;
    int ret;

    br = gpsSetBaudrate(fd, dbgfd, 57600, 'N');
    ret = tcgetattr(fd, &t);
    if (ret != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsDevCreate: Failed tcsetattr err=%d - %s\n", br, strerror(errno));
        return -1;
    }
    t.c_cflag = 0x8b0;
    errno = ret;
    if (tcsetattr(fd, TCSADRAIN, &t) != 0) {
        printf("gpsDevCreate: Failed tcsetattr err=%d - %s\n", br, strerror(errno));
        return -1;
    }
    if (gpsSetRawMode(fd, 16, 1) != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error set gpsSetRawMode error %d\n");
        return -1;
    }
    return 0;
}
