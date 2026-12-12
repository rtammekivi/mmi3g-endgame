#include "flexgps.h"

int FlexGPS_TelegrammQueueElement_setDataValid(struct FlexGPS_QElem *e)
{
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegrammQueueElement_setDataValid $ERR NULL-Ptr call\n");
        return -1;
    }
    e->flags |= 0x20;
    return 0;
}
