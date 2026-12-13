#include "flexgps.h"

extern int FlexGPS_MgrState __asm__("d_0808e4a4");

int FlexGPS_getPublicDrvState(void)
{
    int ret = 0;

    if (FlexGPS_MgrState == 0 || FlexGPS_MgrState == 1 || FlexGPS_MgrState == 2 || FlexGPS_MgrState == 3 ||
        FlexGPS_MgrState == 7 || FlexGPS_MgrState == 10 || FlexGPS_MgrState == 12) {
        ret = 0;
    } else if (FlexGPS_MgrState == 4) {
        ret = (g_FlexGPS.verX1c == g_FlexGPS.verX20) ? 4 : 3;
    } else if (FlexGPS_MgrState == 5 || FlexGPS_MgrState == 8 || FlexGPS_MgrState == 9 || FlexGPS_MgrState == 13) {
        ret = 5;
    } else if (FlexGPS_MgrState == 6) {
        ret = 1;
    } else if (FlexGPS_MgrState == 11) {
        ret = 2;
    }
    return ret;
}
