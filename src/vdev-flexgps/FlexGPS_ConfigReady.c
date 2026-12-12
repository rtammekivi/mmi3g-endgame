#include "flexgps.h"

void FlexGPS_ConfigReady(void)
{
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS-Configuration ready!  (Durchl = %d)\n", FlexGPS_TxCaller);
}
