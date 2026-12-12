#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "flexgps.h"

extern char GPS_ResetDone __asm__("d_0808e628");

int GPS_ResetPinActivate(int on)
{
    int fd;
    int retry;
    char c;

    if (g_FlexGPS.mode != 6) {
        fd = open("/dev/sysregs/GpsReset", O_RDWR, 0);
        if (fd == -1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s error on open FPGA-Pintreiber %s : errno = %d -> %s\n",
                      __func__, "/dev/sysregs/GpsReset", errno, strerror(errno));
            return -1;
        }
        if (on == 1) {
            retry = 3;
            c = 1;
            while (write(fd, &c, 1) != 1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s error writing to dev-sysregs %s : errno = %d -> %s\n",
                          __func__, "/dev/sysregs/GpsReset", errno, strerror(errno));
                if (retry <= 0)
                    break;
                retry--;
            }
            if (GPS_ResetDone == 0)
                GPS_ResetDone = 1;
            else
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s additionally reset Gps receiver\n", __func__);
        } else {
            c = 0;
            retry = 3;
            while (write(fd, &c, 1) != 1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s error writing to dev-sysregs %s : errno = %d -> %s\n",
                          __func__, "/dev/sysregs/GpsReset", errno, strerror(errno));
                if (retry <= 0)
                    break;
                retry--;
            }
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s - !!! Atmel wieder aus dem Reset nehmen\n", __func__);
        }
        close(fd);
    }
    return 0;
}
