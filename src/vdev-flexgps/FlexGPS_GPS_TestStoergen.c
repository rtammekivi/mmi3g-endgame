#include "flexgps.h"

int FlexGPS_GPS_TestStoergen(const struct FlexGPS_StoerGen *p)
{
    if (p == 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_GPS_TestStoergen $ERR NULL-Ptr call\n");
        return -1;
    }
    if (FlexGPS_StoerGenCmd.cmd != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: TestStoerGen ist noch besch\344ftigt mit %d.\n",
                  FlexGPS_StoerGenCmd.cmd);
        return -1;
    }
    FlexGPS_StoerGenCmd.cmd = p->cmd;
    FlexGPS_StoerGenCmd.cnt = p->cnt;
    FlexGPS_StoerGenCmd.val = p->val;
    return 0;
}
