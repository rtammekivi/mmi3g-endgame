/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int DSR_GetPromptGetStatus(void *data, struct GCFStruct *msg) __asm__("FUN_0806a234");

extern char s_081364d4[], s_08137ea0[], s_0813abe4[], s_0813ac34[], s_0813ac6c[], s_0813aca0[], s_0813acd0[],
    s_0813ad08[], s_0813ad48[], s_0813ad98[], s_0813ada0[], s_0813ada8[], s_0813adf0[], s_0813ae08[], s_0813ae60[];

int DSR_GetPromptGetStatus(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    struct GCFStruct *resp = 0;
    int ret = 0;

    if (data == 0)
        ret = 1;
    else {
    enroll = data;
    if (enroll->cdispatcher == 0)
        ret = 1;
    else if (enroll->mutex == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813abe4);
        ret = 1;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ac34);
        ret = 1;
    } else if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ac6c);
        ret = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813aca0);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813acd0);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(enroll->mutex) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ad08);
        } else if (enroll->number >= 0) {
            if (StarRec_PAL_MutexSignal(enroll->mutex) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ad48);
            if (GCFStruct_AppendIdentFV(resp, s_0813ad98, s_08137ea0) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ada8);
                ret = 1;
            }
        } else {
            if (StarRec_PAL_MutexSignal(enroll->mutex) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ad48);
            if (GCFStruct_AppendIdentFV(resp, s_0813ad98, s_0813ada0) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ada8);
                ret = 1;
            }
        }
        if (ret != 1) {
            if (GCFStruct_AppendIdentFV(resp, s_0813adf0, s_081364d4) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ae08);
                ret = 1;
            } else if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ae60);
                ret = 1;
            }
        }
        if (ret == 1) {
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    }
    return ret;
}
