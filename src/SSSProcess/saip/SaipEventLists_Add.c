/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b128[], s_0815b138[], s_0815b18c[], s_0815b19c[];

int SaipEventLists_Add(struct SaipEventLists *lists, struct GCFStruct *gcf)
{
    const char *destAddr = 0;
    const char *trigger = 0;
    const int *cycleTime = 0;
    struct GCFListFV *params = 0;
    struct SaipEvent *event = 0;
    int ret;

    if (lists == 0 || gcf == 0)
        ret = 3;
    else {
        ret = 1;
        event = internStarRec_PAL_calloc(1, sizeof(*event));
        if (event == 0)
            ret = 2;
        else if (GCFStruct_GetString(gcf, s_0815b18c, &destAddr) != 0) {
            ret = 3;
            SaipEvent_DeInit(&event);
        } else if (SaipEventLists_DupString(lists, &event->destAddr, destAddr) != 1 || GCFStruct_GetInteger(gcf, s_0815b19c, &cycleTime) != 0 || SaipEventLists_SetCycleTime(lists, event, *cycleTime) != 1 || GCFStruct_GetNextFV4Name(gcf->values, s_0815b138, &params) != 0 || SaipEventLists_AddParams(lists, event, params) != 1 || GCFStruct_GetIdentifier(gcf, s_0815b128, &trigger) != 0) {
            ret = 3;
            SaipEvent_DeInit(&event);
        } else {
            ret = SaipEventLists_Append(lists, event, trigger);
            if (ret != 1)
                SaipEvent_DeInit(&event);
        }
    }
    return ret;
}
