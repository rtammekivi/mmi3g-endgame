#include <string.h>
#include "flexgps.h"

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
