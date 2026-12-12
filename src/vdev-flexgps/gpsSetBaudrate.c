#include <errno.h>
#include <string.h>
#include <termios.h>
#include "flexgps.h"

int gpsSetBaudrate(int fd, int dbgfd, speed_t baud, char parity)
{
    struct termios t;
    int ret;
    speed_t ispeed;
    speed_t ospeed;

    ret = tcgetattr(fd, &t);
    if (ret != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetBaudrate: Failed tcgetattr err=%d - %s\n", ret, strerror(errno));
        return -1;
    }
    ispeed = cfgetispeed(&t);
    ospeed = cfgetospeed(&t);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetBaudrate: Current Input baud: %ld Output baud: %ld\n", ispeed, ospeed);
    if (cfsetispeed(&t, baud) == -1)
        DbgLvlOut(dbgfd, DbgLvlInfo + 1, "gpsSetBaudrate: Failed to configure input speed in fd [%d] value [%ld]\n",
                  fd, baud);
    if (cfsetospeed(&t, baud) == -1)
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetBaudrate: Failed to configure output speed in fd [%d] value [%ld]\n",
                  fd, baud);
    ret = tcsetattr(fd, TCSADRAIN, &t);
    if (ret != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetBaudrate: Failed tcsetattr err=%d - %s\n", ret, strerror(errno));
        return -1;
    }
    ret = tcgetattr(fd, &t);
    if (ret != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetBaudrate: Failed tcgetattr err=%d - %s\n", ret, strerror(errno));
        return -1;
    }
    ispeed = cfgetispeed(&t);
    ospeed = cfgetospeed(&t);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "gpsSetBaudrate: new     Input baud: %ld Output baud: %ld\n", ispeed, ospeed);
    return 0;
}
