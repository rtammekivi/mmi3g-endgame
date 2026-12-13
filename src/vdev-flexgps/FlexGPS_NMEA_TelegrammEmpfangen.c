#include <string.h>
#include "flexgps.h"

int FlexGPS_TelegrammQueueElement_setDataValid(struct FlexGPS_RxElem *e) __asm__("FUN_08049780");

void FlexGPS_NMEA_TelegrammEmpfangen(unsigned int ts, const char *msg, int len)
{
    struct FlexGPS_RxElem *e;
    int ret;

    if (msg == 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_NMEA_TelegrammEmpfangen $ERR NULL-Ptr call\n");
        return;
    }

    g_FlexGPS.nmeaCnt++;
    e = FlexGPS_TelegrammQueueElement_getLeer(len);
    if (e == 0) {
        if (g_FlexGPS.noRxElemCnt < 5) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "S_NMEA_TelegrammEmpfangen -> $ERR kein Rx-Queue Elem bek.\n");
        }
        return;
    }

    ret = FlexGPS_NMEA_HandleTelegramm(ts, msg, len);
    if (ret != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "NMEA_TelEmpf-> $ERR HandleTelegr ret = %d\n", ret);
    }

    e->type = 1;
    e->x1a = 0;
    e->ts = ts;
    e->len = len;
    e->x1c = 0;
    e->ts2 = ts;
    memcpy(e->data, msg, len);
    ret = FlexGPS_TelegrammQueueElement_setDataValid(e);
    if (ret != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "NMEA_TelEmpf-> $ERR setDataValid ret = %d\n", ret);
    }

    g_FlexGPS.sioNotInTel += (g_FlexGPS.sioSinceTel - len) - 3;
    g_FlexGPS.sioSinceTel = 0;

    if (FlexGPS_RxDumpFd != 0) {
        if (FlexGPS_RxSioCnt - len >= 50) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                "FlexGPS NMEA-Rx $ERR Zu viele Zeichen, ohne da\337 ein Telegramm erkannt wurde: %u - %u strlen = %d\n",
                FlexGPS_RxSioCnt, len, strlen(msg));
            if (DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS NMEA-Rx $ERR |%s|\n", msg) != 0) {
                FlexGPS_HexDump(FlexGPS_RxDumpFd, (unsigned short)FlexGPS_RxSioCnt, 0, "QER", DbgFd);
            }
        }
        FlexGPS_RxSioCnt = 0;
    }
}
