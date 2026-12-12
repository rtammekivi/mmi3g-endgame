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

void FlexGPS_startUpdate(const struct FlexGPS_UpdateInfo *u)
{
    if (u == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_startUpdate $ERR NULL-Ptr call\n");
        return;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS GPS-Firmwareupdate gestartet. (ToDos offen)\n");
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "  - FirmwareLen = %d (0x%X) - pFirmware = %p\n", u->firmwareLen, u->firmwareLen,
              u->pFirmware);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "  - LoaderLen   = %d (0x%X) - pLoader   = %p\n", u->loaderLen, u->loaderLen,
              u->pLoader);
    {
        struct FlexGPS_UpdateInfo *d = &g_FlexGPS.update;

        *d = *u;
    }
    FlexGPS_setUpdateMode(1);
}
