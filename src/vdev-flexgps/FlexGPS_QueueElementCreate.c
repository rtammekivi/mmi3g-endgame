#include "flexgps.h"
#include <stdlib.h>
#include <errno.h>

struct FlexGPS_QElem *FlexGPS_TelegrammQueueLetztes(void)
{
    struct FlexGPS_QElem *n = g_FlexGPS.rxQueue;
    struct FlexGPS_QElem *e = NULL;
    int i;

    if (n != NULL) {
        i = 0;
        e = n;
        for (n = n->next; n != NULL; n = n->next) {
            e = n;
            i++;
            if (i > 100) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "FlexGPS TelegrammQueueLetztes -> $ERR Max Anzahl Pufferpl\344tze \374berschritten\n");
                return NULL;
            }
        }
    }
    return e;
}

struct FlexGPS_QElem *FlexGPS_QueueElementCreate(unsigned long flags, unsigned long size)
{
    struct FlexGPS_QElem *e = NULL;
    struct FlexGPS_QElem *last;
    int n;

    if (g_FlexGPS.qElemCnt >= 100) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                  "FlexGPS QueueElementCreate -> $ERR Max Anzahl Pufferpl\344tze \374berschritten\n");
        return e;
    }
    g_FlexGPS.qElemCnt++;
    n = size + 0x24;
    if (size < 4)
        n = 0x28;
    e = malloc(n);
    if (e == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS QueueElementCreate -> $ERR malloc(%d) errno = %d\n", n, errno);
        return NULL;
    }
    e->next = NULL;
    e->flags = flags;
    e->buf = 0;
    e->telNr = 0;
    e->bufSize = size;
    e->len = 0;
    if (g_FlexGPS.rxQueue == NULL) {
        g_FlexGPS.rxQueue = e;
    } else {
        last = FlexGPS_TelegrammQueueLetztes();
        if (last == NULL) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS QueueElementCreate -> $ERR Listenverkettung ist nicht OK.\n");
            free(e);
            return NULL;
        }
        last->next = e;
    }
    return e;
}
