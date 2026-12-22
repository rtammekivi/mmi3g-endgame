/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08156e90[], s_08156ec0[], s_08156ed0[], s_08156f10[], s_08156f1c[], s_08156f58[], s_08156f8c[],
    s_08156fbc[];

int SAIP_SetSSEParamCB(struct Saip *saip, struct GCFStruct *gcf)
{
    int ret = 0;
    const char *id = 0;
    const char *data = 0;
    int res;
    const char *name = 0;

    if (saip == 0 || gcf == 0)
        ret = 1;
    else {
        SAIP_GetName(saip, &name);
        if (gcf->type != 1) {
            SAIP_SendError(saip, s_08156e90);
            ret = 1;
            res = 3;
        } else if (GCFStruct_GetString(gcf, s_08156ec0, &id) != 0) {
            SAIP_SendError(saip, s_08156ed0);
            res = 3;
        } else if (GCFStruct_GetString(gcf, s_08156f10, &data) != 0) {
            SAIP_SendError(saip, s_08156f1c);
            res = 3;
        } else {
            if (SAIP_WaitSAIPMutex(saip) != 1) {
                SAIP_SendError(saip, s_08156f58);
                res = 3;
            } else {
                res = SAIP_SetSSEData(saip, id, data);
                if (res != 1)
                    SAIP_SendError(saip, s_08156f8c);
            }
            if (SAIP_SignalSAIPMutex(saip) != 1) {
                SAIP_SendError(saip, s_08156fbc);
                res = 3;
            }
        }
        SAIP_SendResponse(saip, res, gcf);
    }
    return ret;
}
