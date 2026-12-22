/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_081554e8[], s_08155514[], s_08155520[], s_0815552c[], s_08155534[];

int Saop_DbgInf_Handler(void *data, struct SaopMessage *msg)
{
    int ret = 1;
    struct SaopSvcComp *comp;

    if (data != 0) {
        comp = data;
        if (msg == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081554e8);
            return 1;
        }
        if (SaopDbgInfo_SetValues(comp->dbg, msg->values) != 0)
            ret = SaopSvcComp_SendIdentFVResp(comp, (struct GCFStruct *)msg, s_08155514, s_08155520);
        else
            ret = SaopSvcComp_SendIdentFVResp(comp, (struct GCFStruct *)msg, s_08155514, s_0815552c);
        if (ret != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08155534);
            ret = 1;
        }
    }
    return ret;
}
