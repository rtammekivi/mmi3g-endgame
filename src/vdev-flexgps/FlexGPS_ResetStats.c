#include "flexgps.h"

void FlexGPS_ResetStats(void)
{
    g_FlexGPS.nmeaCnt = 0;
    g_FlexGPS.ubxCnt = 0;
    g_FlexGPS.sioCnt = 0;
    g_FlexGPS.sioSinceTel = 0;
    g_FlexGPS.sioNotInTel = 0;
    g_FlexGPS.decoderCnt = 0;
    g_FlexGPS.txCnt = 0;
    g_FlexGPS.unknownNmeaCnt = 0;
    g_FlexGPS.deintTooFew = 0;
    g_FlexGPS.deintTooMany = 0;
}
