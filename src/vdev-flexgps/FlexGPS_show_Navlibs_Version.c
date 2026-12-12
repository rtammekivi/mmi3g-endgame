#include "flexgps.h"

const char *NavLibs_Sensors_getVersion(void) __asm__("FUN_080593e0");
const char *NavLibs_Sensors_getDate(void) __asm__("FUN_08059400");
const char *NavLibs_Util_getVersion(void) __asm__("FUN_0805acc0");
const char *NavLibs_Util_getDate(void) __asm__("FUN_0805ace0");

int FlexGPS_show_Navlibs_Version(int fd)
{
    if (fd != 0) {
        DbgLvlOut(fd, DbgLvlInfo + 2, "flexgps uses NavLibs Version %s %s\n", NavLibs_Sensors_getVersion(),
                  NavLibs_Sensors_getDate());
        DbgLvlOut(fd, DbgLvlInfo + 2, "flexgps uses NavLibs Version %s %s\n", NavLibs_Util_getVersion(),
                  NavLibs_Util_getDate());
        return 0;
    }
    DbgLvlOut(1, DbgLvlInfo + 3, "Flexgps $ERR: FlexGPS_show_Navlibs_Version aufruf mit ungueltigen Fd\n");
    return 0;
}

int FlexGPS_Dummy(void)
{
    return 0;
}
