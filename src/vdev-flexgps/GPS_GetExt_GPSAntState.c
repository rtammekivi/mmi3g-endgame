#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "flexgps.h"

extern const char s_OpenErr[] __asm__("s_08084f38");

short GPS_GetExt_GPSAntState(void)
{
    int ret = 0;
    unsigned char antOpen = 0;
    unsigned char antShort = 1;
    unsigned char c;
    int fd;
    int n;

    if (g_FlexGPS.mode == 6) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGps get GPS antenna state from ext.\n");
        fd = open("/dev/sysregs/GPS_ANTO", O_RDWR, 0);
        if (fd == -1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_OpenErr, __func__, "/dev/sysregs/GPS_ANTO", errno, strerror(errno));
            ret = -1;
        } else {
            n = read(fd, &c, 1);
            if (n == -1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s error on read FPGA-Pintreiber %s %dbytes : errno = %d -> %s\n",
                          __func__, "/dev/sysregs/GPS_ANTO", n, errno, strerror(errno));
                ret = -1;
            } else {
                antOpen = c;
            }
            close(fd);
        }
        fd = open("/dev/sysregs/GPS_ANTS", O_RDWR, 0);
        if (fd == -1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_OpenErr, __func__, "/dev/sysregs/GPS_ANTS", errno, strerror(errno));
            ret = -1;
        } else {
            n = read(fd, &c, 1);
            if (n == -1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s error on read FPGA-Pintreiber %s %dbytes : errno = %d -> %s\n",
                          __func__, "/dev/sysregs/GPS_ANTS", n, errno, strerror(errno));
                ret = -1;
            } else {
                antShort = c;
            }
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Ext GPS State pins ant_open=%d ant_short=%d\n", antOpen, antShort);
            close(fd);
            if (ret != -1) {
                if (antOpen == 0 && antShort == 0)
                    ret = GPS_ANTSTATUS_SHORT;
                else if (antOpen == 1 && antShort == 0)
                    ret = GPS_ANTSTATUS_OK;
                else if (antOpen == 1 && antShort == 1)
                    ret = GPS_ANTSTATUS_OPEN;
                else
                    ret = GPS_ANTSTATUS_DONTKNOW;
            }
        }
    }
    return ret;
}
