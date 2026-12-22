/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815ad50[];

int SAIP_SetSSEData(struct Saip *saip, const char *id, const char *data)
{
    int ret = 1;

    if (saip == 0)
        ret = 5;
    else if (saip->state <= 1) {
        SAIP_SendError(saip, s_0815ad50);
        ret = 3;
    } else if (sseSetDataString(saip->sse, id, data) != 0) {
        SAIP_SendSSEError(saip);
        ret = 8;
    }
    return ret;
}
