#include <errno.h>
#include <time.h>
#include "flexgps.h"

extern const char s_HwReq[] __asm__("s_08080664");
extern const char s_HwTimeout[] __asm__("s_08080690");

static int HWStatusAbfragen(struct FlexGPS_HwStatus *out)
{
    int i;

    g_FlexGPS.hwStatusValid = 0;
    FlexGPS_SendUbx(10, 9, 0, 0);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_HwReq);
    i = 0;
    while (g_FlexGPS.hwStatusValid == 0) {
        struct timespec ts = { 0, 100000000 };

        nanosleep(&ts, NULL);
        if (++i > 20) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_HwTimeout);
            return -1;
        }
    }
    if (out != NULL) {
        *out = g_FlexGPS.hw;
        return 0;
    }
    errno = 0x929;
    return -1;
}

int FlexGPS_GPS_AntennenStatusAbfragen(void)
{
    int ret;

    if (g_FlexGPS.updMode == 0) {
    HWStatusAbfragen(NULL);
    ret = -1;
    if (errno == 0x929) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS OK: AntennenStatus Abfragen %d, %d.\n", ((unsigned char *)g_FlexGPS.hw.w)[20], ((unsigned char *)g_FlexGPS.hw.w)[21]);
        ret = (((unsigned char *)g_FlexGPS.hw.w)[21] << 8) + ((unsigned char *)g_FlexGPS.hw.w)[20];
    } else
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: AntennenStatus Abfragen ist fehlgeschlagen.\n");
        return ret;
    }
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "FlexGPS_GPS_AntennenStatusAbfragen GPS-Updatemodus, dann keine Schreibanforderungen von au\xdf" "en annehmen.\n");
        return -1;
    }
