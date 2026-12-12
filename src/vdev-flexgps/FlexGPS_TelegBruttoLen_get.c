#include "flexgps.h"

int FlexGPS_TelegBruttoLen_get(struct FlexGPS_QElem *e)
{
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegBruttoLen_get $ERR NULL-Ptr call\n");
        return -1;
    }
    return (int)e->buf + 16;
}
