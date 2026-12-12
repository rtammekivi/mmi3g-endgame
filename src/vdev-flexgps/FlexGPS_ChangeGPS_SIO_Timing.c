#include "flexgps.h"

int gpsSetRawMode(int fd, int vmin, int vtime) __asm__("FUN_0804b200");

int FlexGPS_ChangeGPS_SIO_Timing(int fd, int fast)
{
    int min = 16;
    int time = 1;

    if (fast != 0) {
        min = 1;
        time = 0;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "ChangeGPS_SIO_Timing: Min = %d, Time = %d\n", min, time);
    return gpsSetRawMode(fd, min, time);
}
