#include <errno.h>
#include <time.h>
#include "flexgps.h"

extern const char s_HwReq[] __asm__("s_08080664");
extern const char s_HwTimeout[] __asm__("s_08080690");

struct FlexGPS_Ant {
    char pad0[0x120];
    unsigned char aStatus;
    unsigned char aPower;
    char pad122[0x178 - 0x122];
    int updMode;
    char pad17c[0x1a4 - 0x17c];
    int hwStatusValid;
};

extern struct FlexGPS_Ant g_Ant __asm__("d_08092a90");

static int HWStatusAbfragen(struct FlexGPS_HwStatus *out)
{
    int i;

    g_Ant.hwStatusValid = 0;
    FlexGPS_SendUbx(10, 9, 0, 0);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_HwReq);
    i = 0;
    while (g_Ant.hwStatusValid == 0) {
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

    if (g_Ant.updMode != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                  "FlexGPS_GPS_AntennenStatusAbfragen GPS-Updatemodus, dann keine Schreibanforderungen von au\xdf" "en annehmen.\n");
        return -1;
    }
    ret = HWStatusAbfragen(NULL);
    if (ret != -1 || errno != 0x929)
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: AntennenStatus Abfragen ist fehlgeschlagen.\n");
    else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS OK: AntennenStatus Abfragen %d, %d.\n", g_Ant.aStatus, g_Ant.aPower);
        ret = g_Ant.aStatus + (g_Ant.aPower << 8);
    }
    return ret;
}
