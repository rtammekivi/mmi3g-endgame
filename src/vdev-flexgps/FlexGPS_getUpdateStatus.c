#include "flexgps.h"

struct FlexGPS_UpdateStatus {
    unsigned int req;
    int x4;
    int value;
};

int FlexGPS_Updater_getProgress(void) __asm__("FUN_08048680");
int FlexGPS_Updater_getResult(void) __asm__("FUN_08048660");

int FlexGPS_getUpdateStatus(struct FlexGPS_UpdateStatus *st)
{
    int ret;

    if (st == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_getUpdateStatus $ERR NULL-Ptr call\n");
        return -1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_getUpdateStatus %d\n", st->req);
    ret = 0;
    switch (st->req) {
    case 0:
        if (g_FlexGPS.drvState == 4)
            ret = 0;
        else if (g_FlexGPS.drvState == 8 || g_FlexGPS.drvState == 5)
            ret = 1;
        else
            ret = 2;
        break;
    case 1:
        if (g_FlexGPS.updMode != 0)
            st->value = 1;
        else
            st->value = 0;
        break;
    case 2:
        st->value = FlexGPS_Updater_getResult();
        break;
    case 3:
        st->value = FlexGPS_Updater_getProgress();
        break;
    default:
        ret = -1;
        break;
    }
    return ret;
}
