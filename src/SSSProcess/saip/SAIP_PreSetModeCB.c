/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08156bcc[], s_08156bf8[], s_08156c28[], s_08156c54[];

int SAIP_PreSetModeCB(struct Saip *saip)
{
    int ret = 0;
    const char *name = 0;

    if (saip == 0)
        ret = 1;
    else {
        SAIP_GetName(saip, &name);
        if (SAIP_WaitSAIPMutex(saip) != 1)
            SAIP_SendError(saip, s_08156bcc);
        else {
            if (SAIP_SendEndMsgToAMX(saip) != 1)
                SAIP_SendError(saip, s_08156bf8);
            if (SAIP_DeInitMode(saip) != 1)
                SAIP_SendError(saip, s_08156c28);
        }
        if (SAIP_SignalSAIPMutex(saip) != 1)
            SAIP_SendError(saip, s_08156c54);
    }
    return ret;
}
