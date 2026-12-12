#include "flexgps.h"
#include <stdio.h>

extern int FlexGPS_QueueFull __asm__("d_0808e614");
extern unsigned int FlexGPS_VollCnt __asm__("d_0808e618");

int FlexGPS_TelegrammQueueElement_Show(struct FlexGPS_QElem *e, int fd, int dump) __asm__("FUN_080498c0");

int FlexGPS_TelegrammQueue_getAeltestes(struct FlexGPS_QElem **out, int peek)
{
    struct FlexGPS_QElem *e;
    struct FlexGPS_QElem *oldest;
    unsigned long min;
    unsigned long mask;
    int i;
    int ret = -1;

    if (out == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegrammQueue_getAeltestes $ERR NULL-Ptr call\n");
        return -1;
    }
    e = g_FlexGPS.rxQueue;
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegrammQueue_getAeltestes -> $ERR Liste existiert nicht.\n");
        *out = NULL;
        return ret;
    }
    i = 0;
    min = 0xfffffffe;
    oldest = NULL;
    do {
        mask = peek == 1 ? 0x20 : 0x10;
        if ((e->flags & mask) != 0) {
            if (e->telNr <= min) {
                min = e->telNr;
                if (min == 0xffffffff) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR -1 in Telegr %d!\n", i);
                    FlexGPS_TelegrammQueueElement_Show(e, fileno(stdout), 1);
                }
                oldest = e;
                if (e == NULL)
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR NULL in Aeltest %d!\n", i);
            }
        } else if (FlexGPS_QueueFull != 0) {
            if ((FlexGPS_VollCnt & 0x1f) == 0x10)
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Voll aber nicht belegt! %d, %d!\n", FlexGPS_VollCnt, i);
            if ((FlexGPS_VollCnt & 0x1f) == 0)
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Voll aber nicht belegt! %d!\n", i);
            FlexGPS_VollCnt++;
        }
        e = e->next;
        if (++i > 100) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS FlexGPS_TelegrammQueue_getAeltestes -> $ERR Max Anzahl Pufferpl\344tze \374berschritten\n");
            *out = NULL;
            return -1;
        }
    } while (e != NULL);
    if (oldest != NULL && (oldest->flags & mask) != 0) {
        *out = oldest;
    } else {
        e = NULL;
        if (FlexGPS_QueueFull != 0)
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: Ausstieg trotz voller Qu Z=%d M=%ld; %d Aelt=%p\n", i,
                      min, g_FlexGPS.telNr, oldest);
        *out = e;
    }
    return 0;
}
