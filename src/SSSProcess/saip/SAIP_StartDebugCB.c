/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08156fbc[], s_0815715c[], s_0815718c[], s_081571c0[], s_081571f0[];

int SAIP_StartDebugCB(struct Saip *saip, struct GCFStruct *gcf)
{
    int ret = 0;
    int mode = 8;
    int res = 1;
    unsigned int opMode = 0;
    const char *name = 0;

    if (saip == 0 || gcf == 0)
        ret = 1;
    else {
        SAIP_GetName(saip, &name);
        if (gcf->type != 1) {
            SAIP_SendError(saip, s_0815715c);
            ret = 1;
        } else if (SAIP_GetOperationMode(saip, &opMode) != 1) {
            SAIP_SendError(saip, s_0815718c);
            SAIP_SendResponse(saip, 3, gcf);
        } else {
            if (SAIP_WaitSAIPMutex(saip) != 1) {
                SAIP_SendError(saip, s_081571c0);
                res = 3;
            } else {
                if (opMode <= 1 || ((res = SAIP_SetDebugMode(saip, gcf, &mode)) == 1 && mode != 8))
                    res = SAIP_AddDbgRequest(saip, gcf);
                else if (res == 1) {
                    res = SAIP_ResetDbgModes(saip);
                    if (res != 1)
                        SAIP_SendError(saip, s_081571f0);
                }
                if (SAIP_SignalSAIPMutex(saip) != 1) {
                    SAIP_SendError(saip, s_08156fbc);
                    res = 3;
                }
            }
            SAIP_SendResponse(saip, res, gcf);
        }
    }
    return ret;
}
