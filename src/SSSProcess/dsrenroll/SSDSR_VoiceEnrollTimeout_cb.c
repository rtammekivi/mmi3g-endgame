/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSDSR_VoiceEnrollTimeout_cb(void *timer, struct SSDsrEnroll *enroll) __asm__("FUN_080699e8");
int SSDsrEnroll_HandleTimeout(void *data) __asm__("FUN_08069598");
int SSDsr_CallAsync(void *dsr, int (*fn)(void *data), void *data) __asm__("FUN_080e6790");

extern char s_0813a324[], s_0813a364[];

int SSDSR_VoiceEnrollTimeout_cb(void *timer, struct SSDsrEnroll *enroll)
{
    int ret = -1;

    if (enroll != 0 && enroll->cdispatcher != 0) {
        if (enroll->dsr == 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a324);
        } else if (timer == 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a364);
        } else {
            if (SSDsr_CallAsync(enroll->dsr, SSDsrEnroll_HandleTimeout, enroll) == 1)
                ret = 0;
        }
    }
    return ret;
}
