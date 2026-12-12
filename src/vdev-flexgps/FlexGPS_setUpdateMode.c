#include "flexgps.h"

void FlexGPS_setUpdateMode(int mode)
{
    int ret;

    if (mode == 0) {
        ret = FlexGPS_ChangeGPS_SIO_Timing(g_FlexGPS.sioFd, 0);
        if (ret != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_setUpdMode $ERR: FlexGPS_ChangeGPS_SIO_Timing ret = %d\n", ret);
    }
    if (g_FlexGPS.updMode != mode) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_setUpdateMode() Update mode changed from %d to %d\n",
                  g_FlexGPS.updMode, mode);
        g_FlexGPS.updMode = mode;
    }
}
