#include "flexgps.h"

int FlexGPS_TelegrammQueueElement_Show(struct FlexGPS_QElem *e, int fd, int dump)
{
    int ret;

    if (e == NULL) {
        DbgLvlOut(fd, DbgLvlInfo + 3, "FlexGPS_TelegrammQueueElement_Show $ERR NULL-Ptr call\n");
        return -1;
    }
    DbgLvlOut(fd, DbgLvlInfo + 1, "FlexGPS RxQueue Element %p\n", e);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   Nachfolger       %p\n", e->next);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   Timestamp        %lu\n", (unsigned long)e->buf);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   Flags            0x%lX\n", e->flags);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   LaufendeTelegrNr %lu\n", e->telNr);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   Puffergroesse    %lu\n", e->bufSize);
    DbgLvlOut(fd, DbgLvlInfo + 1, "   AnzahlNutzdaten  %u\n", e->len);
    ret = DbgLvlOut(fd, DbgLvlInfo + 1, "   Datenzeiger      %p\n", e->data);
    if (dump != 0) {
        if (ret != 0)
            FlexGPS_HexDump((int)e->data, (unsigned short)e->bufSize, 0, "QEL", fd);
    }
    return 0;
}
