#include "flexgps.h"

int FlexGPS_CountExtraUbx(void)
{
    g_FlexGPS.extraUbxCnt++;
    return 0;
}
