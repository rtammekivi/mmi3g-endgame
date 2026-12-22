/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIP_SetAmxChannels(struct Saip *saip, void *data, struct SaipAmxCtrl *ctrl, struct SaipAmxCtrl *refCtrl)
{
    int ret = 1;

    if (saip == 0)
        ret = 5;
    else if (data == 0 || ctrl == 0 || refCtrl == 0)
        ret = 4;
    else {
        saip->amxData = data;
        saip->amxCtrl = ctrl;
        saip->amxRefCtrl = refCtrl;
    }
    return ret;
}
