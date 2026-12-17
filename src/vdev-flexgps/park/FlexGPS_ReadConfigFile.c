#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "flexgps.h"

struct FlexGPS_ConfigFile {
    unsigned char *buf;
    int ok;
    int len;
};

extern struct FlexGPS_ConfigFile FlexGPS_CfgFile __asm__("d_08092c4c");
extern unsigned int FlexGPS_CfgSeed __asm__("d_0808d6d8");
extern const char s_PercentC[] __asm__("d_08082ce8");

short FlexGPS_ReadConfigFile(FILE *f)
{
    unsigned char *start;
    int c = 0;
    unsigned int s;
    unsigned int r;

    FlexGPS_CfgFile.ok = 0;
    start = malloc(0x1000);
    FlexGPS_CfgFile.buf = start;
    if (start == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR (0x%X -> %s) GPS config file memory allocate %dbytes\n", errno,
                  strerror(errno), 0x1000);
        return -1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS GPS config file allocate (0x%X , %dbytes )\n", start, 0x1000);
    if (f == NULL) {
        free(FlexGPS_CfgFile.buf);
        return -1;
    }
    FlexGPS_CfgSeed = 0xff1cf1e3;
    while (!feof(f)) {
        c = fgetc(f);
        if (feof(f)) {
            FlexGPS_CfgFile.len = FlexGPS_CfgFile.buf - start;
            FlexGPS_CfgFile.buf = start;
            if (FlexGPS_CfgFile.len > 0x1000) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                          "FlexGPS $ERR: GPS config file size nOK, decoded %dbytes (%dbytes exp.)\n",
                          FlexGPS_CfgFile.len, 0x1000);
                FlexGPS_CfgFile.ok = 0;
            } else {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS GPS config dyn. file size %dbytes - OK!\n",
                          FlexGPS_CfgFile.len);
                if (strnicmp("#!14!GPS-ATMEL-CONFIG", (char *)FlexGPS_CfgFile.buf, 21) == 0) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS GPS config, checked Id match ! \n");
                    FlexGPS_CfgFile.ok = 1;
                } else {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: GPS config, checked Id does not match !!! \n");
                    FlexGPS_CfgFile.ok = 0;
                }
            }
            DbgLvlOut(DbgFd, DbgLvlInfo + 1,
                      "FlexGPS GPS config file header: %c%c%c%c ConfVer. %c%c%c%c%c FWVer %c%c%c Date "
                      "%c%c%c%c%c%c%c%c%c%c zyklT. %c%c HW: %c%c%c%c PId: %c%c%c%c%c%c\n",
                      FlexGPS_CfgFile.buf[0], FlexGPS_CfgFile.buf[1], FlexGPS_CfgFile.buf[2], FlexGPS_CfgFile.buf[3],
                      FlexGPS_CfgFile.buf[22], FlexGPS_CfgFile.buf[23], FlexGPS_CfgFile.buf[24],
                      FlexGPS_CfgFile.buf[25], FlexGPS_CfgFile.buf[26], FlexGPS_CfgFile.buf[28],
                      FlexGPS_CfgFile.buf[29], FlexGPS_CfgFile.buf[30], FlexGPS_CfgFile.buf[32],
                      FlexGPS_CfgFile.buf[33], FlexGPS_CfgFile.buf[34], FlexGPS_CfgFile.buf[35],
                      FlexGPS_CfgFile.buf[36], FlexGPS_CfgFile.buf[37], FlexGPS_CfgFile.buf[38],
                      FlexGPS_CfgFile.buf[39], FlexGPS_CfgFile.buf[40], FlexGPS_CfgFile.buf[41],
                      FlexGPS_CfgFile.buf[46], FlexGPS_CfgFile.buf[47], FlexGPS_CfgFile.buf[49],
                      FlexGPS_CfgFile.buf[50], FlexGPS_CfgFile.buf[51], FlexGPS_CfgFile.buf[52],
                      FlexGPS_CfgFile.buf[54], FlexGPS_CfgFile.buf[55], FlexGPS_CfgFile.buf[56],
                      FlexGPS_CfgFile.buf[57], FlexGPS_CfgFile.buf[58], FlexGPS_CfgFile.buf[59]);
            FlexGPS_CfgFile.buf = start;
            return c;
        }
        s = FlexGPS_CfgSeed;
        r = (s >> 1) | (s << 31);
        r += (r & 0xff0000) >> 16;
        FlexGPS_CfgSeed = r - (((r >> 8) & 0xff) << 16);
        *FlexGPS_CfgFile.buf++ = c ^ s;
        DbgLvlOut(DbgFd, DbgLvlInfo, s_PercentC, c ^ s);
        c = 0;
    }
    return c;
}
