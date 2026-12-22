/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int DSR_SetParam(void *handle, int id, ...) __asm__("FUN_080aa180");
int DsrF_AbortRecog(void *handle) __asm__("FUN_080ad894");
int DSR_GetState(void *handle, unsigned short *state) __asm__("FUN_080aee18");
int DsrF_RegisterCallbackEx(void *handle, int type, void *call, void *arg) __asm__("FUN_080b026c");
int SSDsr_StopAudio(void *dsr) __asm__("FUN_080e699c");
int SSDsr_SendClosed(void *dsr) __asm__("FUN_080e8a28");
int SSDsrEnroll_HandleTimeout(struct SSDsrEnroll *enroll) __asm__("FUN_08069598");

extern char s_08136344[], s_08139dd4[], s_08139ec4[], s_08139efc[], s_08139f38[], s_08139f80[], s_08139fd4[],
    s_0813a008[], s_0813a054[], s_0813a094[], s_0813a0e8[], s_0813a0f4[], s_0813a148[];

int SSDsrEnroll_HandleTimeout(struct SSDsrEnroll *enroll)
{
    struct { unsigned short state; } s;

    if (enroll == 0)
        return 0;
    if (StarRec_PAL_MutexWait(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139ec4);
    if (enroll->f120 != 1) {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        return 1;
    }
    if (StarRec_PAL_MutexWait(enroll->f80) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139f38);
    if (enroll->f60 == 0) {
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139f80);
        return 0;
    }
    if (SSDsr_StopAudio(enroll->dsr) != 0) {
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08139fd4, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a054);
        return 0;
    }
    if (DsrF_RegisterCallbackEx(SSDsr_GetF12(enroll->dsr), 0, 0, 0) != 0 || DSR_GetState(SSDsr_GetF12(enroll->dsr),
                                                                                         &s.state) != 0) {
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a054);
        return 0;
    }
    if (s.state == 10 || s.state == 12) {
        if (DsrF_AbortRecog(SSDsr_GetF12(enroll->dsr)) != 0 || DSR_SetParam(SSDsr_GetF12(enroll->dsr), 270, 0) != 0) {
            if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
            if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a008);
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a054);
            return 0;
        }
    }
    if (SSDsr_SendClosed(enroll->dsr) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a094);
    enroll->f120 = 2;
    if (GCFStruct_AppendIdentFV(enroll->f60, s_08139dd4, s_0813a0e8) != 0) {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a008);
        GCFStruct_FreeGCFStruct(enroll->f60);
        enroll->f60 = 0;
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a0f4);
        return 0;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, enroll->f60) != 0) {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a008);
        GCFStruct_FreeGCFStruct(enroll->f60);
        enroll->f60 = 0;
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a148);
        return 0;
    }
    enroll->f60 = 0;
    if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139efc);
    if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a008);
    return 1;
}
