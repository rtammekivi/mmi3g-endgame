#include <time.h>
#include "flexgps.h"

int FlexGPS_TelegrammQueueElement_Show(struct FlexGPS_QElem *e, int fd, int verbose) __asm__("FUN_080498c0");

int FlexGPS_TelegrammQueueElement_ShowAll(int fd, int verbose)
{
    int ret = -1;
    int z = 0;

    if (z) {
max_err:
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_TelegrammQueueElement_ShowAll -> $ERR Max Anzahl Pufferpl\344tze \374berschritten\n");
        return -1;
    }

    if (g_FlexGPS.rxQueue != 0) {
        struct FlexGPS_QElem *e = g_FlexGPS.rxQueue;
        int cnt = 0;
        do {
            struct timespec ts;
            DbgLvlOut(fd, DbgLvlInfo + 1, "----------- Nr. %d -------------\n", cnt);
            FlexGPS_TelegrammQueueElement_Show(e, fd, verbose);
            e = e->next;
            cnt++;
            if (cnt > 100)
                goto max_err;
            ts.tv_sec = 0;
            ts.tv_nsec = 125000000;
            nanosleep(&ts, 0);
            ret = 0;
        } while (e != 0);
    }
    if (z)
        goto max_err;
    return ret;
}
