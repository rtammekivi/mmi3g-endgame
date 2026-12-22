/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSDsr_SetTimer(void *dsr, void *call, void *arg) __asm__("FUN_080e6698");
int SSDsr_Finish(void *dsr) __asm__("FUN_080e9970");
int SSDsrEnroll_HandleTimeout(void *data) __asm__("FUN_08069598");
int SSDsrEnroll_CtrlRsetCb(void *data) __asm__("FUN_0806b4e8");

extern char s_0813ca3c[], s_0813ca84[], s_0813cad4[], s_0813cb20[], s_0813cb68[], s_0813cba8[], s_0813cbf0[],
    s_0813cc30[], s_0813cc64[], s_0813cc94[], s_0813ccd8[];

int SSDsrEnroll_CtrlRsetCb(void *data)
{
    int ret = 0;
    struct SSDsrEnroll *enroll;

    if (data == 0)
        ret = 1;
    else {
    enroll = data;
    if (enroll->cdispatcher == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ca3c);
        ret = 1;
    } else if (enroll->f76 == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ca84);
        ret = 1;
    } else if (enroll->mutex == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cad4);
        ret = 1;
    } else if (enroll->f72 == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cb20);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cb68);
        if (enroll->f120 == 1) {
            if (SSDsr_SetTimer(enroll->dsr, 0, 0) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cba8);
        }
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cbf0);
        if (SSDsrEnroll_HandleTimeout(enroll) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cc30);
            ret = 1;
        } else if (SSDsr_Finish(enroll->dsr) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cc64);
            ret = 1;
        }
        if (StarRec_PAL_MutexWait(enroll->f76) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cc94);
        enroll->f92[0] = 0;
        if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ccd8);
        StarRec_PAL_MutexWait(enroll->mutex);
        if (enroll->number >= 0) {
            StarRec_PAL_MutexSignal(enroll->mutex);
            if (enroll->source != 0 && enroll->extension != 0)
                SSDsrEnroll_StorePattern(enroll, enroll->number, enroll->rulename);
        } else
            StarRec_PAL_MutexSignal(enroll->mutex);
    }
    }
    return ret;
}
