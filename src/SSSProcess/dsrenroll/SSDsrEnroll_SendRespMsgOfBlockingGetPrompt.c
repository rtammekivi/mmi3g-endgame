/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSDsrEnroll_SendRespMsgOfBlockingGetPrompt(struct SSDsrEnroll *enroll, const char *result) __asm__("FUN_0806d0e4");

extern char s_0813ead0[], s_0813eb80[], s_0813ebf0[], s_0813ec50[], s_0813ecb0[];

int SSDsrEnroll_SendRespMsgOfBlockingGetPrompt(struct SSDsrEnroll *enroll, const char *result)
{
    int ret = 0;

    if (enroll == 0 || enroll->cdispatcher == 0) {
        ret = 1;
    } else if (enroll->f64 == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813eb80);
        ret = 1;
    } else if (result == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ebf0);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(enroll->f64, s_0813ead0, result) != 0) {
        GCFStruct_FreeGCFStruct(enroll->f64);
        enroll->f64 = 0;
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ec50);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, enroll->f64) != 0) {
        GCFStruct_FreeGCFStruct(enroll->f64);
        enroll->f64 = 0;
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ecb0);
        ret = 1;
    } else {
        enroll->f64 = 0;
    }
    return ret;
}
