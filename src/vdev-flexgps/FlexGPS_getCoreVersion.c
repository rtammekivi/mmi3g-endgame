#include "flexgps.h"

short FlexGPS_getCoreVersion(void)
{
    short v = -1;

    pthread_mutex_lock(&FlexGPS_VersionMutex);
    if (g_FlexGPS.verValid)
        v = g_FlexGPS.verMinor + g_FlexGPS.verMajor * 100;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
    return v;
}
