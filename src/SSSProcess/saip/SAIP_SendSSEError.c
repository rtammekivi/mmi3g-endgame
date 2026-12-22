/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08157ec4[];

int SAIP_SendSSEError(struct Saip *saip)
{
    int ret = 1;
    char msg[200];

    if (saip == 0)
        ret = 5;
    else if (dynstring_reset(saip->sseError) != 0 || sseGetErrorMessage(saip->sse,
                                                                        msg) != 0 || dynstring_append(saip->sseError,
                                                                                                      s_08157ec4, msg) != 0)
        ret = 3;
    else
        SAIP_SendError(saip, saip->sseError->str);
    return ret;
}
