/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815aab8[], s_0815aaec[], s_0815ab48[], s_0815ab80[], s_0815abcc[], s_0815ac08[], s_0815ac3c[],
    s_0815ac78[], s_0815acac[], s_0815ace0[], s_0815ad18[];

void SAIP_AmxPreModeSwitchCB(void *data, const char *modeName)
{
    struct Saip *saip = data;
    int ret = 1;
    int res;
    int go;
    unsigned int mode = 0;
    const char *name = 0;

    if (saip == 0 || modeName == 0)
        return;
    if (modeName == 0)
        return;
    SAIP_GetName(saip, &name);
    res = SAIP_GetModeType(saip, modeName, &mode);
    if (res != 1)
        SAIP_SendError(saip, s_0815aab8);
    else {
        switch (mode) {
        case 0:
            SAIP_SendInfo(saip, s_0815aaec);
            mode = 1;
            go = 1;
            break;
        case 1:
            go = 1;
            break;
        default:
            go = 1;
            break;
        }
        if (go == 1) {
            ret = SAIP_WaitSAIPMutex(saip);
            if (ret != 1)
                SAIP_SendError(saip, s_0815ab48);
            else {
                if (SaipEventLists_Send(saip->events, saip, 0, saip->state) != 1)
                    SAIP_SendError(saip, s_0815ab80);
                if (SAIP_SendEndMsgToAMX(saip) != 1)
                    SAIP_SendError(saip, s_0815abcc);
                ret = SAIP_DeInitMode(saip);
                if (ret != 1)
                    SAIP_SendError(saip, s_0815ac08);
                if (mode == 1) {
                    if (SAIP_SetOperationMode(saip, 1) != 1) {
                        SAIP_SendError(saip, s_0815ac3c);
                        ret = 3;
                    }
                } else if (res == 1) {
                    ret = SAIP_InitMode(saip, modeName);
                    if (ret != 1) {
                        SAIP_SendError(saip, s_0815ac78);
                        if (SAIP_DeInitMode(saip) != 1)
                            SAIP_SendError(saip, s_0815acac);
                    }
                }
            }
            if (ret == 1 && mode != 1) {
                if (SAIP_SetDebugModes(saip) != 1)
                    SAIP_SendError(saip, s_0815ace0);
            }
            if (SAIP_SignalSAIPMutex(saip) != 1)
                SAIP_SendError(saip, s_0815ad18);
        }
    }
}
