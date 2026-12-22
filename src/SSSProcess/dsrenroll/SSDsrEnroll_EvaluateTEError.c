/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSDsrEnroll_EvaluateTEError(struct SSDsrEnroll *enroll, int error, const char *msg,
                                int *abort) __asm__("FUN_080659d4");

extern char s_08136294[], s_08136298[], s_081362d4[], s_0813630c[], s_08136344[], s_0813634c[];

int SSDsrEnroll_EvaluateTEError(struct SSDsrEnroll *enroll, int error, const char *msg, int *abort)
{
    int ret = 1;
    int found = 0;
    unsigned int i;

    if (enroll == 0 || enroll->dsr == 0 || enroll->cdispatcher == 0) {
        ret = 0;
    } else if (msg == 0) {
        ret = 0;
    } else if (abort == 0) {
        ret = 0;
    } else if (error != 0) {
        if (enroll->numIgnoredErrors != 0) {
            if (enroll->ignoredErrors != 0) {
                for (i = 0; i < enroll->numIgnoredErrors; i++) {
                    if (enroll->ignoredErrors[i] == error) {
                        if (enroll->f108 == 1) {
                            CDispatcher_SendError2Router(enroll->cdispatcher, msg);
                            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136294,
                                                  DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136298);
                            }
                            *abort = 0;
                        } else {
                            CDispatcher_SendError2Router(enroll->cdispatcher, msg);
                            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136294,
                                                  DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                                CDispatcher_SendError2Router(enroll->cdispatcher, s_08136298);
                            }
                        }
                        i = enroll->numIgnoredErrors;
                        found = 1;
                    }
                }
                if (!found)   {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813630c);
                    if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813634c);
                    }
                    ret = 0;
                }
         ret = 0;   } else {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081362d4);
                ret = 0;
            }
        } else if (error == 50 || error == 60 || error == 61 || error == 56 || error == 66 || error == 67 ||
                   error == 70 || error == 5) {
            if (enroll->f108 == 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, msg);
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08136294, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_08136298);
                }
                *abort = 0;
            } else {
                CDispatcher_SendInfo2Router(enroll->cdispatcher, msg);
                if (SSDsr_SetErrorMsg(enroll->dsr, s_08136294, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_08136298);
                }
            }
        } else {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813630c);
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1) {
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813634c);
            }
            ret = 0;
        }
    }
    return ret;
}
