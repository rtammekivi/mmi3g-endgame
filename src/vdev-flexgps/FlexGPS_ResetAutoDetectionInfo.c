#include "flexgps.h"

extern int FlexGPS_DetectState __asm__("d_0808e4b4");

void FlexGPS_ResetAutoDetectionInfo(void)
{
    pthread_mutex_lock(&FlexGPS_VersionMutex);
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Reset all detect GPS ID's in FlexGPS_ResetAutoDetectionInfo()\n");
    g_FlexGPS.model = 0;
    g_FlexGPS.verX1c = 0;
    g_FlexGPS.verX18 = 0;
    g_FlexGPS.verValid = 0;
    FlexGPS_DetectState = 0;
    pthread_mutex_unlock(&FlexGPS_VersionMutex);
}
