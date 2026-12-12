#include "flexgps.h"

short FlexGPS_getCoreVersion(void)
{
    short v = -1;

    pthread_mutex_lock(&FlexGPS_VersionMutex);
    if (g_FlexGPS.ver.valid)
        v = g_FlexGPS.ver.minor + g_FlexGPS.ver.major * 100;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
    return v;
}
