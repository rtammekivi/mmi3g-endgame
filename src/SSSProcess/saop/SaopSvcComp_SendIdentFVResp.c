/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_081551bc[], s_081551f0[], s_08155238[], s_0815527c[];

int SaopSvcComp_SendIdentFVResp(struct SaopSvcComp *comp, struct GCFStruct *msg, const char *name, const char *value)
{
    int ret = 0;
    struct GCFStruct *resp = 0;

    if (comp == 0)
        ret = 1;
    else if (msg == 0 || name == 0 || value == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081551bc);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081551f0);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(resp, name, value) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08155238);
        GCFStruct_FreeGCFStruct(resp);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(comp->cdispatcher, resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0815527c);
        GCFStruct_FreeGCFStruct(resp);
        ret = 1;
    }
    return ret;
}
