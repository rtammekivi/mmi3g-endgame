#include "flexgps.h"

extern int FlexGPS_MgrState __asm__("d_0808e4a4");

int FlexGPS_getGPSFlashStatus(void)
{
    int st;

    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "call FlexGPS_getGPSFlashStatus\n");
    st = FlexGPS_MgrState;
    if (st >= 2 && st <= 4) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_getGPSFlashStatus - Request permitted\n", 2);
        if (g_FlexGPS.verX20 == 2) {
            if (g_FlexGPS.verX1c == 2) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_getGPSFlashStatus - 1 - Flash OK\n", 2);
                g_FlexGPS.flashState = 0;
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "FlexGPS_getGPSFlashStatus - 2 - Flashstart without success - ROM firmware was started\n", 2);
                g_FlexGPS.flashState = 1;
            }
        } else if (g_FlexGPS.verX1c != 2) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS_getGPSFlashStatus - 4 - Flash state unknown cause current configuration does not need/allowes the Flash access\n", 2);
            g_FlexGPS.flashState = 2;
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS_getGPSFlashStatus - 3 - wrong Starttype , but Flash OK - Maybe the sysregs GPSROM signal is inverted\n", 2);
            g_FlexGPS.flashState = 0;
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "$ERR FlexGPS - GPS flash state %d, FLASH start insteadt ROM start, dev-sysregs GPSROM signal inverted \n", 2);
        }
        st = g_FlexGPS.flashState;
        if (st == 1)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS - GPS flash state is %d (0=OK, 1=Flash Error, 2=flash state unknown, 3=res. not available )\n", st);
        else
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS - GPS flash state is %d (0=OK, 1=Flash Error, 2=flash state unknown, 3=res. not available )\n", st);
    } else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS - GPS flash state is not available at the moment, drv state %d \n", st);
        st = 3;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_getGPSFlashStatus - returns %d\n", st);
    return st;
}
