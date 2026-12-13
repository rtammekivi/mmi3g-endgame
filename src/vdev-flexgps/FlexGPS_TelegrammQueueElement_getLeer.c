#include "flexgps.h"

extern int FlexGPS_QueueFullFlag __asm__("d_0808e614");

struct FlexGPS_RxElem *FlexGPS_TelegrammQueueElement_getLeer(int len)
{
    struct FlexGPS_QElem *e;
    int cnt;

    if (g_FlexGPS.rxQueue == 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegrammQueueElement_getLeer -> $ERR Liste existiert nicht.\n");
        return 0;
    }
    e = g_FlexGPS.rxQueue;
    cnt = 0;
    do {
        if ((e->flags & 0x10) == 0 && e->bufSize >= (unsigned long)len)
            goto found;
        cnt++;
        e = e->next;
        if (cnt > 100)
            goto max_err;
    } while (e != 0);

    FlexGPS_QueueFullFlag = 1;
    if (g_FlexGPS.noRxElemCnt < 5) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                  "FlexGPS_TelegrammQueueElement_getLeer -> Nix passendes gefunden(%d Bytes) %d Belegt\n",
                  len, cnt);
    } else if (g_FlexGPS.noRxElemCnt == 5) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "  -> Gebe Belegt-Fehlermeldung auf mit %ld Telegr.\n", 5L);
    }
    g_FlexGPS.noRxElemCnt++;
    e = 0;
done:
    return (struct FlexGPS_RxElem *)e;

max_err:
    DbgLvlOut(DbgFd, DbgLvlInfo + 3,
              "FlexGPS_TelegrammQueueElement_getLeer -> $ERR Max Anzahl Pufferpl\344tze \374berschritten\n");
    return 0;

found:
    {
        unsigned int nr = g_FlexGPS.telNr;
        int z = 0;

        e->flags |= 0x10;
        nr++;
        if (nr == 0) {
            nr = 1;
            g_FlexGPS.telNr = nr;
        } else {
        Lelse:
            g_FlexGPS.telNr = nr;
        }
        if (z)
            goto Lelse;
        *(unsigned int *)&e->telNr = nr;
    }
    if (g_FlexGPS.noRxElemCnt != 0) {
        g_FlexGPS.noRxElemCnt--;
        if (g_FlexGPS.noRxElemCnt == 4) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS_TelegrammQueueElement_getLeer() Belegt-Fehlermeldung wieder freigegeben\n");
        }
    }
    goto done;
}
