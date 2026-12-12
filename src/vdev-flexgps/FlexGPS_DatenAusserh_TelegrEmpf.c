#include "flexgps.h"

extern int FlexGPS_ExtRxCnt __asm__("d_0808e4bc");

void FlexGPS_DatenAusserh_TelegrEmpf(int reason, const unsigned char *data, unsigned int len)
{
    if (data == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_DatenAusserh_TelegrEmpf $ERR NULL-Ptr call\n");
        return;
    }
    if (reason != 0 || FlexGPS_ExtRxCnt < 0) {
        if (FlexGPS_ExtRxCnt < 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Reason 0(%u): ", FlexGPS_ExtRxCnt);
        FlexGPS_ExtRxCnt++;
        if ((FlexGPS_ExtRxCnt & 0x7f) == 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS $Ext-Rx: %u, %u - %u: ", FlexGPS_ExtRxCnt, reason, len);
            if (len == 1)
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "'0x%02X'\n", data[0]);
            else if (DbgLvlOut(DbgFd, DbgLvlInfo + 1, "'Dump:\n") != 0)
                FlexGPS_HexDump((int)data, (unsigned short)len, 0, "ERx", DbgFd);
        }
    }
    g_FlexGPS.decoderCnt += len;
}
