/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b0b4[], s_0815b11c[], s_0815b128[], s_0815b138[], s_0815b148[];

int SaipEventLists_SendSSEParamEvents(struct SaipEventLists *lists, struct Saip *saip, unsigned int no)
{
    int err = 0;
    int ret = 1;
    int res = 0;
    struct SaipEvent *event = 0;
    struct GCFStruct *gcf = 0;
    struct GCFListFV *params = 0;

    if (lists == 0 || saip == 0) {
        ret = 4;
    } else {
        event = lists->lists[no];
        for (; event != 0 && ret == 1;) {
            err = GCFStruct_CreateEvnt(event->destAddr, s_0815b11c, &gcf);
            if (err != 0) {
                ret = 3;
            } else if (GCFStruct_AppendIdentFV(gcf, s_0815b128, s_0815b0b4) != 0) {
                ret = 3;
            } else if (GCFStruct_InitListFV(&params, s_0815b138) != 0 || SaipEventLists_SetSSEEventParams(lists, saip,
                                                                                                          event, params) != 1 || GCFStruct_AppendFV(gcf, params) != 0) {
                ret = 3;
            } else if (SAIP_SendGCFStruct2Router(saip, gcf) != 1) {
                SAIP_SendError(saip, s_0815b148);
                ret = 3;
            } else {
                gcf = 0;
                params = 0;
            }
            if (gcf != 0) {
                GCFStruct_FreeGCFStruct(gcf);
                gcf = 0;
            }
            if (params != 0) {
                GCFStruct_FreeFV(params);
                params = 0;
            }
            event = event->next;
        }
    }
    return ret;
}
