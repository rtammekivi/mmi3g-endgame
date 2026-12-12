#include <errno.h>
#include <string.h>
#include <unistd.h>
#include "flexgps.h"

extern int FlexGPS_TxCaller __asm__("d_0808e4ac");

int FlexGPS_Tx(const char *buf, int len)
{
    int n;

    if (buf == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS Tx $ERR: NULL ptr call %u, SIO_FD = %d\n", len, g_FlexGPS.sioFd);
        return -1;
    }
    g_FlexGPS.txCnt++;
    n = write(g_FlexGPS.sioFd, buf, len);
    if (n != len) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS-Tx $ERR:%u / %u, errno=%d -> %s, SIO_FD = %d\n", n, len, errno,
                  strerror(errno), g_FlexGPS.sioFd);
    } else {
        g_FlexGPS.extraUbxCnt++;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS-Tx: %ld, %d Z", g_FlexGPS.txCnt, n);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, " von %s %d\n", "<QNX todo>", FlexGPS_TxCaller);
    }
    return n;
}
