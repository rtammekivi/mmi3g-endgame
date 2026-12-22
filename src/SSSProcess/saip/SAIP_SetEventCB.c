/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08156ff0[], s_0815701c[], s_08157024[], s_0815705c[], s_0815706c[], s_08157098[], s_081570a8[],
    s_081570d0[], s_08157100[], s_0815712c[];

int SAIP_SetEventCB(void *data, struct GCFStruct *gcf)
{
    int ret = 0;
    struct Saip *saip;
    int res;
    const char *name = 0;
    const char *mode = 0;

    if (data == 0 || gcf == 0)
        ret = 1;
    else {
        saip = data;
        SAIP_GetName(saip, &name);
        if (gcf->type != 1) {
            SAIP_SendError(saip, s_08156ff0);
            ret = 1;
        }
        if (GCFStruct_GetIdentifier(gcf, s_0815701c, &mode) != 0) {
            SAIP_SendError(saip, s_08157024);
            ret = 1;
            res = 3;
        } else if (StarRec_PAL_strcmp(mode, s_0815705c) == 0) {
            if (SAIP_WaitSAIPMutex(saip) != 1) {
                SAIP_SendError(saip, s_081570d0);
                res = 3;
            } else {
                res = SAIP_RemoveEvent(saip, gcf);
                if (res != 1)
                    SAIP_SendError(saip, s_0815706c);
                if (SAIP_SignalSAIPMutex(saip) != 1) {
                    SAIP_SendError(saip, s_0815712c);
                    res = 3;
                }
            }
        } else if (StarRec_PAL_strcmp(mode, s_08157098) == 0) {
            if (SAIP_WaitSAIPMutex(saip) != 1) {
                SAIP_SendError(saip, s_081570d0);
                res = 3;
            } else {
                res = SAIP_AddEvent(saip, gcf);
                if (res != 1)
                    SAIP_SendError(saip, s_08157100);
                if (SAIP_SignalSAIPMutex(saip) != 1) {
                    SAIP_SendError(saip, s_0815712c);
                    res = 3;
                }
            }
        } else {
            SAIP_SendError(saip, s_081570a8);
            res = 3;
        }
        SAIP_SendResponse(saip, res, gcf);
    }
    return ret;
}
