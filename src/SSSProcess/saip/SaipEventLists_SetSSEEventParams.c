/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b0dc[], s_0815b118[];

int SaipEventLists_SetSSEEventParams(struct SaipEventLists *lists, struct Saip *saip, struct SaipEvent *event, struct GCFListFV *params)
{
    int ret = 1;
    unsigned int i = 0;
    char *value = 0;
    struct GCFListFV *fv = 0;
    const char *str;
    const char *id;

    if (lists == 0 || saip == 0 || event == 0) {
        ret = 4;
    } else {
        while (i < event->paramCnt && ret == 1) {
            id = event->params[i];
            if (SAIP_GetSSEData(saip, id, &value) != 1) {
                SAIP_SendError(saip, s_0815b0dc);
                str = s_0815b118;
            } else {
                str = value;
            }
            ret = SaipEvent_CreateParamFV(&fv, id, str);
            if (ret != 1) {
                GCFStruct_FreeFV(fv);
                fv = 0;
            } else if (GCFStruct_AppendListFV(params, fv) != 0) {
                GCFStruct_FreeFV(fv);
                ret = 3;
                fv = 0;
            }
            fv = 0;
            i++;
            if (value != 0) {
                internStarRec_PAL_free(value);
                value = 0;
            }
        }
    }
    return ret;
}
