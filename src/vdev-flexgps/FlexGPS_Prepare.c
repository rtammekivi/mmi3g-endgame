#include "flexgps.h"

int FlexGPS_Updater_Prepare(void) __asm__("FUN_08048cc0");

int FlexGPS_Prepare(void)
{
    int ret = FlexGPS_Updater_Prepare();

    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Prepare aufgerufen return %d\n", ret);
    return ret;
}
