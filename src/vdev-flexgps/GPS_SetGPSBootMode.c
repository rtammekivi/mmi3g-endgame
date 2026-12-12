#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include "flexgps.h"

extern const char s_OpenErr[] __asm__("s_08084f38");

int GPS_SetGPSBootMode(int mode)
{
    int fd;
    char c;

    if (g_FlexGPS.mode != 6) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGps start GPS_SetGPSBootMode Mode %d (0=ROM 1=Flash 2=CHECKDEV)\n", mode);
        fd = open("/dev/sysregs/GpsRom", O_RDWR, 0);
        if (fd == -1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_OpenErr,
                      __func__, "/dev/sysregs/GpsRom", errno, strerror(errno));
            return -1;
        }
        if (mode == 1) {
            c = 0;
            write(fd, &c, 1);
        } else if (mode == 0) {
            c = 1;
            write(fd, &c, 1);
        }
        close(fd);
    }
    return 0;
}
