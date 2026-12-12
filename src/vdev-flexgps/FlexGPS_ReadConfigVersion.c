#include <string.h>
#include "flexgps.h"

extern const char s_CfgVersionErr[] __asm__("s_080805e4");
extern const char s_Err[] __asm__("s_08080628");

static short getCoreVersion(void)
{
    short v = -1;

    pthread_mutex_lock(&FlexGPS_VersionMutex);
    if (g_FlexGPS.verValid)
        v = g_FlexGPS.verMinor + g_FlexGPS.verMajor * 100;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
    return v;
}

void FlexGPS_ReadConfigVersion(void)
{
    struct FlexGPS_Config cfg;
    int ret;

    g_FlexGPS.coreVersion = getCoreVersion();
    if (g_FlexGPS.cfgUser == 1)
        ret = GpsGetUbxConfig(g_FlexGPS.cfgUserVersion, &cfg);
    else
        ret = GpsGetUbxConfig(GpsGetUbxConfigVersion(g_FlexGPS.coreVersion), &cfg);
    if (ret == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, s_CfgVersionErr,
                  g_FlexGPS.coreVersion, GpsGetUbxConfigVersion(g_FlexGPS.coreVersion));
        g_FlexGPS.cfgVersion = 0;
        strncpy(g_FlexGPS.cfgName, s_Err, 32);
        return;
    }
    g_FlexGPS.cfgVersion = (cfg.x20 << 16) | (cfg.x22 << 8) | cfg.x24;
    strncpy(g_FlexGPS.cfgName, cfg.name, 32);
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s version %lu.%lu.%lu\n", g_FlexGPS.cfgName, g_FlexGPS.cfgVersion >> 16,
              (g_FlexGPS.cfgVersion >> 8) & 0xff, g_FlexGPS.cfgVersion & 0xff);
}
