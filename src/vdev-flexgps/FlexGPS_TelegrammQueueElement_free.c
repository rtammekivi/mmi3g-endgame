#include "flexgps.h"

extern struct FlexGPS_QElem *FlexGPS_QueueReadElem __asm__("d_0808e614");

int FlexGPS_TelegrammQueueElement_free(struct FlexGPS_QElem *e)
{
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegrammQueueElement_free $ERR NULL-Ptr call\n");
        return -1;
    }
    e->flags &= ~0x20;
    e->len = 1234;
    e->flags &= ~0x10;
    FlexGPS_QueueReadElem = 0;
    return 0;
}
