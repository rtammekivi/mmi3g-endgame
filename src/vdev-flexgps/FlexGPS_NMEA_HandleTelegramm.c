#include <string.h>
#include "flexgps.h"

extern const char s_GPTXT[] __asm__("s_0807f6f8");
extern const char s_Q[] __asm__("s_0807f700");
extern const char s_GP[] __asm__("s_0807f708");

static const char *TxtPrefix(int mode)
{
    const char *p;

    switch (mode) {
    case 0:
        p = s_GPTXT;
        break;
    default:
        p = s_Q;
        break;
    case 1:
        p = s_GP;
        break;
    }
    return p;
}

int FlexGPS_NMEA_HandleTelegramm(unsigned int ts, const char *msg, int len)
{
    int i = 0;
    int handled = 0;
    int n, ret;
    const char *p;

    if (msg == 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_NMEA_HandleTelegramm $ERR NULL-Ptr call\n");
        return -1;
    }
    do {
        register int (*mc)(const void *, const void *, size_t) __asm__("r3");
        p = TxtPrefix(i);
        n = strlen(p);
        mc = memcmp;
        if (mc(p, msg, n) == 0) {
            if (i == 0) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Calling HandleTXT: %s\n", __FUNCTION__, msg);
                ret = FlexGPS_NMEA_HandleTXT((void *)ts, msg + n, len - n);
                if (ret != 0)
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "NMEA_HandleTel -> $ERR HandleTxt ret = %d\n", ret);
                handled = 1;
            } else if (i == 1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Calling HandleNMEA: %s\n", msg);
                n++;
                ret = FlexGPS_NMEA_HandleTXT((void *)ts, msg + n, len - n);
                if (ret != 0)
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "NMEA_HandleTel -> $ERR HandleTxt ret = %d\n", ret);
                handled = 1;
            }
        }
        i++;
    } while ((i < 2) & !handled);
    if (!handled)
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s() Unhandled NMEA Message: %s\n", __FUNCTION__, msg);
    return 0;
}
