/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

extern char s_0813ae98[], s_0813aef8[], s_0813af58[], s_0813af68[], s_0813afc8[];

int SSDsrEnroll_SendRespMsgOfGetPromptWait(struct SSDsrEnroll *enroll, struct GCFStruct *resp, const char *result)
    __asm__("FUN_0806a3c4");

int SSDsrEnroll_SendRespMsgOfGetPromptWait(struct SSDsrEnroll *enroll, struct GCFStruct *resp, const char *result)
{
    int ret = 0;

    if (enroll == 0) {
        ret = 1;
    } else if (enroll->cdispatcher == 0) {
        ret = 1;
    } else if (resp == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ae98);
        ret = 1;
    } else if (result == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813aef8);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(resp, s_0813af58, result) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813af68);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813afc8);
        ret = 1;
    } else {
        resp = 0;
    }
    if (resp != 0)
        GCFStruct_FreeGCFStruct(resp);
    return ret;
}
