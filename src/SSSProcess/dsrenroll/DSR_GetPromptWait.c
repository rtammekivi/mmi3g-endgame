/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSDsrEnroll_SendRespMsgOfGetPromptWait(struct SSDsrEnroll *enroll, struct GCFStruct *resp,
                                           const char *result) __asm__("FUN_0806a3c4");
int DSR_GetPromptWait(void *data, struct GCFStruct *msg) __asm__("FUN_0806a45c");

extern char s_081364d4[], s_0813a0e8[], s_0813b030[], s_0813b07c[], s_0813b0ac[], s_0813b0dc[], s_0813b11c[],
    s_0813b144[], s_0813b178[], s_0813b1ac[], s_0813b1e8[], s_0813b220[];

int DSR_GetPromptWait(void *data, struct GCFStruct *msg)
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
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b030);
        ret = 1;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b07c);
        ret = 1;
    } else if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b0ac);
        ret = 1;
    } else if (msg->type == 3) {
        StarRec_PAL_MutexWait(enroll->mutex);
        if (enroll->number >= 0 && enroll->f68 != 0) {
            if (SSDsrEnroll_SendRespMsgOfGetPromptWait(enroll, enroll->f68, s_0813a0e8) != 0) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b0dc);
                ret = 1;
            }
            enroll->f68 = 0;
        }
        StarRec_PAL_MutexSignal(enroll->mutex);
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b11c);
        ret = 1;
    } else if (enroll->f68 != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b144);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b178);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(enroll->mutex) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b1ac);
        } else {
            if (enroll->number < 0) {
                if (SSDsrEnroll_SendRespMsgOfGetPromptWait(enroll, resp, s_081364d4) != 0) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b1e8);
                    ret = 1;
                }
                resp = 0;
            } else {
                enroll->f68 = resp;
                resp = 0;
            }
        }
        if (StarRec_PAL_MutexSignal(enroll->mutex) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b220);
    }
    if (ret == 1 && resp != 0)
        GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}
