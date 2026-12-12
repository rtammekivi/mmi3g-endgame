#include "flexgps.h"

int FlexGPS_GPS_Reset(int mode)
{
    unsigned char hot[4] = { 0x7c, 0x07, 0x02, 0x00 };
    unsigned char cold[4] = { 0xff, 0x07, 0x02, 0x00 };

    if (mode == 2) {
        FlexGPS_SendUbx(6, 4, cold, 4);
        return 0;
    }
    if (mode == 1) {
        FlexGPS_SendUbx(6, 4, hot, 4);
        return 0;
    }
    return 0;
}
