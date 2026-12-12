#include <string.h>
#include "flexgps.h"

struct FlexGPS_Config {
    char name[0x20];
    short x20;
    short x22;
    short x24;
    short x26;
    short x28;
    short x2a;
};

int GpsGetUbxConfigVersion(short ver) __asm__("FUN_08054dc0");
int GpsGetUbxConfig(int cfg, struct FlexGPS_Config *out) __asm__("FUN_08054f00");

int FlexGPS_GetUbxConfig(int ver, struct FlexGPS_Config *cfg)
{
    if (g_FlexGPS.mode == 6) {
        memcpy(cfg, "NMEA standart config (Atlasii)", 31);
        cfg->x20 = 1;
        cfg->x22 = 0;
        cfg->x24 = 0;
        cfg->x26 = 1;
        cfg->x28 = 0;
        cfg->x2a = 0;
        return 0;
    }
    int (*get)(int, struct FlexGPS_Config *) = GpsGetUbxConfig;
    return get(GpsGetUbxConfigVersion(ver), cfg);
}
