/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f804[], s_0813f844[], s_0813f888[], s_0813f890[], s_0813f8a8[], s_0813f8c4[], s_0813f904[];

int sAmxSvcComp_SendResponse(struct AmxSvcComp *comp, struct GCFStruct *msg, int error)
{
    int ret = 0;
    struct GCFStruct *resp = 0;

    if (comp == 0) {
        ret = 1;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813f804);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813f844);
        ret = 1;
    } else {
        if (error == 0) {
            if (GCFStruct_AppendIdentFV(resp, s_0813f888, s_0813f890) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0813f8c4);
                ret = 1;
            }
        } else {
            if (GCFStruct_AppendIdentFV(resp, s_0813f888, s_0813f8a8) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0813f8c4);
                ret = 1;
            }
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(comp->cdispatcher, resp) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0813f904);
                ret = 1;
            }
        }
    }
    if (ret != 0) {
        if (resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}
