/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_08155574[], s_081555a4[], s_081555ec[], s_081555f4[], s_08155608[], s_08155610[], s_08155668[],
    s_0815567c[], s_081556d8[], s_081556ec[], s_081556f4[], s_08155738[], s_08155784[];

static inline int SaopSvcComp_SendVersionResp(struct SaopSvcComp *comp, struct GCFStruct *msg)
{
    int ret = 0;
    struct GCFStruct *resp = 0;

    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081555a4);
        ret = 1;
    } else if (SaopSvcComp_AppendVersionInfo(comp, resp, s_081555f4, s_08155608, s_081555ec) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08155610);
        GCFStruct_FreeGCFStruct(resp);
        ret = 1;
    } else if (SaopSvcComp_AppendVersionInfo(comp, resp, s_08155668, 0, 0) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0815567c);
        GCFStruct_FreeGCFStruct(resp);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(resp, s_081556d8, s_081556ec) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081556f4);
        GCFStruct_FreeGCFStruct(resp);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(comp->cdispatcher, resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08155738);
        GCFStruct_FreeGCFStruct(resp);
        ret = 1;
    }
    return ret;
}

int Saop_GetVersion_Handler(void *data, struct GCFStruct *msg)
{
    int ret = 0;
    struct SaopSvcComp *comp;

    if (data == 0)
        ret = 1;
    else {
    comp = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08155574);
        ret = 1;
    } else {
        ret = SaopSvcComp_SendVersionResp(comp, msg);
        if (ret != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08155784);
            ret = 1;
        }
    }
    }
    return ret;
}
