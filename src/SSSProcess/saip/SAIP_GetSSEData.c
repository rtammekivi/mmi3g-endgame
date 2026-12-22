/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815ad84[];

int SAIP_GetSSEData(struct Saip *saip, const char *id, char **data)
{
    int err = 0;
    int ret = 1;
    int len = 0;
    char *buf = 0;

    if (saip == 0)
        ret = 5;
    else if (saip->state <= 1) {
        SAIP_SendError(saip, s_0815ad84);
        ret = 3;
    } else if ((err = sseGetDataString(saip->sse, id, 0, &len)) != 4506) {
        SAIP_SendSSEError(saip);
        ret = 8;
    } else {
        buf = internStarRec_PAL_calloc(len + 1, 1);
        if (buf == 0)
            ret = 2;
        else if (sseGetDataString(saip->sse, id, buf, &len) != 0) {
            SAIP_SendSSEError(saip);
            ret = 8;
        } else
            *data = buf;
    }
    if (ret != 1) {
        if (buf != 0)
            internStarRec_PAL_free(buf);
    }
    return ret;
}
