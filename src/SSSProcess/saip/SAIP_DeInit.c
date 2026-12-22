/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08157668[], s_08157694[], s_081576c8[], s_081576f8[], s_08157724[];

int SAIP_DeInit(struct Saip **saip)
{
    int ret = 0;
    const char *name = 0;

    if (saip == 0 || *saip == 0)
        ret = 1;
    else {
        SAIP_GetName(*saip, &name);
        if (SAIP_WaitSAIPMutex(*saip) != 1)
            SAIP_SendError(*saip, s_08157668);
        else {
            if (SAIP_SendEndMsgToAMX(*saip) != 1)
                SAIP_SendError(*saip, s_08157694);
            if (SAIP_DeInitMode(*saip) != 1)
                SAIP_SendError(*saip, s_081576c8);
            if (SAIP_SignalSAIPMutex(*saip) != 1)
                SAIP_SendError(*saip, s_081576f8);
        }
        if (SAIP_DeInitHandle(saip) != 1)
            SAIP_SendError(*saip, s_08157724);
    }
    return ret;
}
