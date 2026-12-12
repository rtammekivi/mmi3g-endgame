#include <errno.h>
#include <time.h>
#include "flexgps.h"

extern struct FlexGPS_HwStatus FlexGPS_HwStatus __asm__("d_08092b9c");

int FlexGPS_GPS_HWStatusAbfragen(struct FlexGPS_HwStatus *out)
{
    int i;

    g_FlexGPS.hwStatusValid = 0;
    FlexGPS_SendUbx(10, 9, 0, 0);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS_HW_Statusanfrage-Telegramm gesendet\n");
    i = 0;
    while (g_FlexGPS.hwStatusValid == 0) {
        struct timespec ts = { 0, 100000000 };

        nanosleep(&ts, NULL);
        if (++i > 20) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: GPS_HW-Status Antworttelegramm kommt nicht.\n");
            return -1;
        }
    }
    if (out != NULL) {
        *out = FlexGPS_HwStatus;
        return 0;
    }
    errno = 0x929;
    return -1;
}
