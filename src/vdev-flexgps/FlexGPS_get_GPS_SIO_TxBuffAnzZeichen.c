#include <devctl.h>
#include <errno.h>
#include <string.h>
#include <sys/dcmd_chr.h>
#include "flexgps.h"

int FlexGPS_get_GPS_SIO_TxBuffAnzZeichen(void)
{
    int size;
    int ret;

    ret = devctl(g_FlexGPS.sioFd, DCMD_CHR_OSCHARS, &size, sizeof(size), NULL);
    if (ret != EOK) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                  "FlexGPS_get_GPS_SIO_TxBuffAnzZeichen $ERR DCMD_CHR_OSCHARS -> %d, errno=%d  SIO_FD = %d %s.\n", size, ret,
                  g_FlexGPS.sioFd, strerror(ret));
        size = ret;
    }
    return size;
}
