#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "flexgps.h"

extern unsigned int FlexGPS_CfgSeed __asm__("d_0808d6d8");

short FlexGPS_ReadConfigFile(FILE *f)
{
    unsigned char *start;
    int c = 0;
    unsigned int s;
    unsigned int r;

    g_FlexGPS.cfgUser = 0;
    start = malloc(0x1000);
    g_FlexGPS.cfgBuf = start;
    if (start == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR (0x%X -> %s) GPS config file memory allocate %dbytes\n", errno,
                  strerror(errno), 0x1000);
        return -1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS GPS config file allocate (0x%X , %dbytes )\n", start, 0x1000);
    if (f != NULL) {
        FlexGPS_CfgSeed = 0xff1cf1e3;
        while (!feof(f)) {
            c = fgetc(f);
            if (feof(f)) {
                g_FlexGPS.cfgLen = g_FlexGPS.cfgBuf - start;
                g_FlexGPS.cfgBuf = start;
                if (g_FlexGPS.cfgLen <= 0x1000) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS GPS config dyn. file size %dbytes - OK!\n",
                              g_FlexGPS.cfgLen);
                    if (_strnicmp("#!14!GPS-ATMEL-CONFIG", (char *)g_FlexGPS.cfgBuf, 21) != 0) {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: GPS config, checked Id does not match !!! \n");
                        g_FlexGPS.cfgUser = 0;
                    } else {
                        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS GPS config, checked Id match ! \n");
                        g_FlexGPS.cfgUser = 1;
                    }
                } else {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                              "FlexGPS $ERR: GPS config file size nOK, decoded %dbytes (%dbytes exp.)\n",
                              g_FlexGPS.cfgLen, 0x1000);
                    g_FlexGPS.cfgUser = 0;
                }
                DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                          "FlexGPS GPS config file header: %c%c%c%c ConfVer. %c%c%c%c%c FWVer %c%c%c Date "
                          "%c%c%c%c%c%c%c%c%c%c zyklT. %c%c HW: %c%c%c%c PId: %c%c%c%c%c%c\n",
                          g_FlexGPS.cfgBuf[0], g_FlexGPS.cfgBuf[1], g_FlexGPS.cfgBuf[2], g_FlexGPS.cfgBuf[3],
                          g_FlexGPS.cfgBuf[22], g_FlexGPS.cfgBuf[23], g_FlexGPS.cfgBuf[24],
                          g_FlexGPS.cfgBuf[25], g_FlexGPS.cfgBuf[26], g_FlexGPS.cfgBuf[28],
                          g_FlexGPS.cfgBuf[29], g_FlexGPS.cfgBuf[30], g_FlexGPS.cfgBuf[32],
                          g_FlexGPS.cfgBuf[33], g_FlexGPS.cfgBuf[34], g_FlexGPS.cfgBuf[35],
                          g_FlexGPS.cfgBuf[36], g_FlexGPS.cfgBuf[37], g_FlexGPS.cfgBuf[38],
                          g_FlexGPS.cfgBuf[39], g_FlexGPS.cfgBuf[40], g_FlexGPS.cfgBuf[41],
                          g_FlexGPS.cfgBuf[46], g_FlexGPS.cfgBuf[47], g_FlexGPS.cfgBuf[49],
                          g_FlexGPS.cfgBuf[50], g_FlexGPS.cfgBuf[51], g_FlexGPS.cfgBuf[52],
                          g_FlexGPS.cfgBuf[54], g_FlexGPS.cfgBuf[55], g_FlexGPS.cfgBuf[56],
                          g_FlexGPS.cfgBuf[57], g_FlexGPS.cfgBuf[58], g_FlexGPS.cfgBuf[59]);
                g_FlexGPS.cfgBuf = start;
                break;
            }
            s = FlexGPS_CfgSeed;
            r = (s >> 1) | (s << 31);
            unsigned int y = r + ((r & 0xff0000) >> 16);
            FlexGPS_CfgSeed = y - (((y >> 8) & 0xff) << 16);
            *g_FlexGPS.cfgBuf++ = c ^ s;
            DbgLvlOut(DbgFd, DbgLvlInfo, "%c", c ^ s);
            c = 0;
        }
    } else {
        free(g_FlexGPS.cfgBuf);
        return -1;
    }
    return c;
}
