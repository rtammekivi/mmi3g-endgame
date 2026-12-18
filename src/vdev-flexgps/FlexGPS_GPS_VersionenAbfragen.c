#include <string.h>
#include <time.h>
#include "flexgps.h"

struct FlexGPS_GpsVersion {
    int model;
    int state;
    int coreVersion;
    unsigned long cfgVersion;
    char cfgName[32];
    char swVersion[30];
    char hwVersion[10];
    char romVersion[30];
    char extVersion[30];
};

extern const char s_VersionRequestSent[] __asm__("s_080804d4");
extern const char s_NmeaConfig[] __asm__("s_080804f8");

static short getCoreVersion(void)
{
    short v = -1;

    pthread_mutex_lock(&FlexGPS_VersionMutex);
    if (g_FlexGPS.verValid)
        v = g_FlexGPS.verMinor + g_FlexGPS.verMajor * 100;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
    return v;
}

static void sendVersionRequest(void)
{
    FlexGPS_SendUbx(10, 4, 0, 0);
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, s_VersionRequestSent);
}

static int getUbxConfig(int ver, struct FlexGPS_Config *cfg)
{
    if (g_FlexGPS.mode == 6) {
        memcpy(cfg, s_NmeaConfig, 31);
        cfg->x20 = 1;
        cfg->x22 = 0;
        cfg->x24 = 0;
        cfg->x26 = 1;
        cfg->x28 = 0;
        cfg->x2a = 0;
        return 0;
    }
    return GpsGetUbxConfig(GpsGetUbxConfigVersion(ver), cfg);
}

int FlexGPS_GPS_VersionenAbfragen(struct FlexGPS_GpsVersion *out)
{
    int ret = -1;
    int v;
    int i;
    struct FlexGPS_Config cfg;

    if (out == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_GPS_VersionenAbfragen $ERR NULL-Ptr call\n");
        return -1;
    }
    v = getCoreVersion();
    if (v < 0) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS_GPS_VersionenAbfragen $ERR Receiver not ready.\n");
    } else {
        ret = 0;
        if (g_FlexGPS.x7c == -2) {
            g_FlexGPS.x7c = -3;
            sendVersionRequest();
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "GPS_Versionsanfragefunktion aufgerufen\n");
            i = 0;
            while (g_FlexGPS.x7c == -3) {
                struct timespec ts = { 0, 100000000 };

                nanosleep(&ts, NULL);
                if (++i > 20) {
                    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: GPS_Versionsinfo Antworttelegramm kommt nicht.\n");
                    return -1;
                }
            }
        } else {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, " GPS_Versionsinfo war bereits verf\xfc" "gbar\n");
        }
        if (ret == 0) {
            g_FlexGPS.x78 = g_FlexGPS.model;
            g_FlexGPS.coreVersion = v;
            if (getUbxConfig(v, &cfg) == -1) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 3, "FlexGPS $ERR: GpsGetUbxConfigVersion() scheitert; Rev = %d -> %p.\n", v,
                          GpsGetUbxConfigVersion(v));
                g_FlexGPS.cfgVersion = 0;
                strncpy(g_FlexGPS.cfgName, "-ERR-", 32);
            } else {
                if (g_FlexGPS.cfgUser == 1) {
                    GpsGetUbxConfig(g_FlexGPS.cfgUserVersion, &cfg);
                    g_FlexGPS.cfgVersion = (cfg.x20 << 16) | (cfg.x22 << 8) | cfg.x24;
                } else {
                    g_FlexGPS.cfgVersion = (cfg.x20 << 16) | (cfg.x22 << 8) | cfg.x24;
                }
                strncpy(g_FlexGPS.cfgName, cfg.name, 32);
            }
            *out = *(struct FlexGPS_GpsVersion *)&g_FlexGPS.x78;
        }
    }
    return ret;
}
