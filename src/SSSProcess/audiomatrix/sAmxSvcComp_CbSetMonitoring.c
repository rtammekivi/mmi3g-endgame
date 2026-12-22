/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813fec8[], s_0813ff08[], s_0813ff44[], s_0813ff94[], s_0813ffa8[], s_0813ffe8[], s_0813fffc[],
    s_0814003c[], s_08140080[];

int sAmxSvcComp_CbSetMonitoring(void *data, void *message)
{
    struct AmxSvcComp *comp = data;
    struct GCFStruct *msg = message;
    int ret = 0;
    struct GCFListFV *channels = 0;
    const int *cycle = 0;

    if (comp == 0)
        ret = 1;
    else if (msg == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813fec8);
        ret = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813ff08);
        ret = 1;
    } else if (comp->module->trace == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813ff44);
        ret = 1;
    } else if (GCFStruct_GetFVInteger(msg->values, s_0813ff94, &cycle) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813ffa8);
        ret = 1;
    } else if (GCFStruct_GetNextFV4Name(msg->values, s_0813ffe8, &channels) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813fffc);
        ret = 1;
    } else if (AudioMatrix_SetTrace(comp->matrix, channels, *cycle, comp->module->trace) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0814003c);
        ret = 1;
    }
    if (comp != 0) {
        if (ret == 0) {
            if (sAmxSvcComp_SendResponse(comp, msg, 0) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08140080);
                ret = 1;
            }
        } else {
            if (sAmxSvcComp_SendResponse(comp, msg, 1) != 0)
                CDispatcher_SendError2Router(comp->cdispatcher, s_08140080);
            ret = 1;
        }
    }
    return ret;
}
