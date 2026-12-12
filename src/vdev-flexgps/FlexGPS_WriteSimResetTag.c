#include <string.h>
#include <unistd.h>
#include "flexgps.h"

void FlexGPS_WriteSimResetTag(void)
{
    char buf[256];
    int n;

    strcpy(buf, "$GPTXT,01,01,02,EXT_GPSRESET\r\n");
    n = write(g_FlexGPS.sioFd, buf, strlen(buf));
    if (n != strlen(buf))
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Error writing GPS Reset tag to simulator (wrote %d-%d )", n, strlen(buf));
    else
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS - wrote GPS Reset tag to simulator\n");
}
