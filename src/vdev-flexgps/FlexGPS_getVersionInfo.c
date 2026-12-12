#include "flexgps.h"

struct FlexGPS_VersionInfo {
    const char *header;
    const char *date;
    const char *time;
    const char *label;
    const char *labelDate;
    const char *sensors;
    const char *sensorsDate;
    const char *util;
    const char *utilDate;
    const char *end;
};

extern const char FlexGPS_rcsid[] __asm__("s_0807f594");
extern struct FlexGPS_VersionInfo FlexGPS_VersionInfo __asm__("d_0808e50c");

const char *FlexGPS_getLabel(void) __asm__("FUN_0804a1a0");
const char *FlexGPS_getLabelDate(void) __asm__("FUN_0804a1c0");
const char *NavLibs_Sensors_getVersion(void) __asm__("FUN_080593e0");
const char *NavLibs_Sensors_getDate(void) __asm__("FUN_08059400");
const char *NavLibs_Util_getVersion(void) __asm__("FUN_0805acc0");
const char *NavLibs_Util_getDate(void) __asm__("FUN_0805ace0");

struct FlexGPS_VersionInfo *FlexGPS_getVersionInfo(void)
{
    FlexGPS_VersionInfo.header = FlexGPS_rcsid;
    FlexGPS_VersionInfo.date = "Jul  2 2010";
    FlexGPS_VersionInfo.time = "10:41:11";
    FlexGPS_VersionInfo.label = FlexGPS_getLabel();
    FlexGPS_VersionInfo.labelDate = FlexGPS_getLabelDate();
    FlexGPS_VersionInfo.sensors = NavLibs_Sensors_getVersion();
    FlexGPS_VersionInfo.sensorsDate = NavLibs_Sensors_getDate();
    FlexGPS_VersionInfo.util = NavLibs_Util_getVersion();
    FlexGPS_VersionInfo.utilDate = NavLibs_Util_getDate();
    FlexGPS_VersionInfo.end = 0;
    return &FlexGPS_VersionInfo;
}
