#include "flexgps.h"

unsigned int FlexGPS_GPS_TestStoergenRxModifiz(char *buf, unsigned int pos, unsigned int max)
{
    if (buf == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_GPS_TestStoergenRxModifiz $ERR NULL-Ptr call\n");
        return -1;
    }
    if (FlexGPS_StoerGenCmd.cmd != 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS StoerGen Befehl %d.\n", FlexGPS_StoerGenCmd.cmd);
        if (FlexGPS_StoerGenCmd.cmd == 1) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, " StoerGen Befehl pre  %d (%ld, 0x02%lX) %d.\n", 1,
                      FlexGPS_StoerGenCmd.cnt, FlexGPS_StoerGenCmd.val, pos);
            while (FlexGPS_StoerGenCmd.cnt != 0) {
                if (pos + 1 >= max)
                    break;
                buf[pos] = FlexGPS_StoerGenCmd.val;
                pos++;
                FlexGPS_StoerGenCmd.cmd = 0;
                FlexGPS_StoerGenCmd.cnt--;
            }
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, " StoerGen Befehl post %d (%ld, 0x02%lX) %d.\n",
                      FlexGPS_StoerGenCmd.cmd, FlexGPS_StoerGenCmd.cnt, FlexGPS_StoerGenCmd.val, pos);
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS StoerGen $ERR unbekannter Befehl %d.\n",
                      FlexGPS_StoerGenCmd.cmd);
            FlexGPS_StoerGenCmd.cmd = 0;
        }
    }
    return pos;
}
