/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int DSR_SetParam(void *handle, int id, ...) __asm__("FUN_080aa180");
int SSDsr_StartRecog(void *dsr, const char *rules, int mode, int init_timeout, int max_timeout, int fin_timeout,
                     const char *name, int last) __asm__("FUN_080e8be8");
int SSDsr_SetId(void *dsr, struct GCFStruct *msg) __asm__("FUN_080e650c");
int SSDsr_RegisterDSRCallbackEventChange(void *dsr, void *call, void *arg) __asm__("FUN_080e65b4");
int SSDsr_SetTimer(void *dsr, void *call, void *arg) __asm__("FUN_080e6698");
int SSDSR_VoiceEnrollTimeout_cb(void *timer, struct SSDsrEnroll *enroll) __asm__("FUN_080699e8");
void DsrEnrollCallback(void *handle, int type, unsigned short *result, void *data) __asm__("FUN_0806920c");
int SSDsrEnroll_HandleTimeout(struct SSDsrEnroll *enroll) __asm__("FUN_08069598");
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *name, int **value);
int DSR_VoiceEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_08069a48");

extern char s_08136344[], s_081364d4[], s_081364dc[], s_08139784[], s_08139d0c[], s_08139dd4[], s_0813a3a0[],
    s_0813a3d0[], s_0813a414[], s_0813a440[], s_0813a468[], s_0813a4a8[], s_0813a4d0[], s_0813a4f8[], s_0813a524[],
    s_0813a560[], s_0813a590[], s_0813a598[], s_0813a5c8[], s_0813a5d8[], s_0813a610[], s_0813a61c[], s_0813a654[],
    s_0813a660[], s_0813a698[], s_0813a6cc[], s_0813a6f4[], s_0813a714[], s_0813a738[], s_0813a758[], s_0813a788[],
    s_0813a7ac[], s_0813a7e0[], s_0813a800[], s_0813a844[], s_0813a884[];

static inline const char *VoiceEnroll(struct SSDsrEnroll *enroll, const char *rules, int init_timeout, int max_timeout,
                                      int fin_timeout)
{
    if (enroll == 0)
        return s_081364dc;
    if (init_timeout < 0 || max_timeout < 0 || fin_timeout < 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813a6cc, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
        return s_081364dc;
    }
    if (enroll->enrollRule == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813a6f4, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
        return s_081364dc;
    }
    if (enroll->f40 < 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813a714, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
        return s_081364dc;
    }
    if (rules == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813a738, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
        return s_081364dc;
    }
    if (DSR_SetParam(SSDsr_GetF12(enroll->dsr), 270, 1) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
        return s_081364dc;
    }
    if (SSDsr_StartRecog(enroll->dsr, rules, 1, init_timeout, max_timeout, fin_timeout, s_08139784, 1) != 0) {
        if (DSR_SetParam(SSDsr_GetF12(enroll->dsr), 270, 0) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a758);
        return s_081364dc;
    }
    if (SSDsr_RegisterDSRCallbackEventChange(enroll->dsr, DsrEnrollCallback, enroll) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813a788, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
        return s_081364dc;
    }
    if (SSDsr_SetTimer(enroll->dsr, SSDSR_VoiceEnrollTimeout_cb, enroll) != 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813a7ac, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
        return s_081364dc;
    }
    if (StarRec_PAL_MutexWait(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a440);
    if (enroll->f120 == 2 || enroll->f120 == 0)
        enroll->f120 = 1;
    if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
    return s_081364d4;
}

int DSR_VoiceEnroll(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rules = 0;
    int *init_timeout = 0;
    int *max_timeout = 0;
    int *fin_timeout = 0;
    struct GCFStruct *resp = 0;
    const char *text = 0;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a3a0);
        return 1;
    }
    if (enroll->f72 == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a3d0);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a414);
    if (msg->type == 3) {
        if (StarRec_PAL_MutexWait(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a440);
        if (enroll->f120 == 1) {
            if (SSDsr_SetTimer(enroll->dsr, 0, 0) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a468);
        }
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
        if (SSDsrEnroll_HandleTimeout(enroll) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4f8);
            return 1;
        }
        return 0;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4d0);
        return 1;
    }
    if (StarRec_PAL_MutexWait(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a440);
    if (enroll->f120 == 1) {
        if (SSDsr_SetTimer(enroll->dsr, 0, 0) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a468);
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
        if (SSDsrEnroll_HandleTimeout(enroll) != 1) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4f8);
            return 1;
        }
    } else {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
    }
    if (SSDsr_SetId(enroll->dsr, msg) != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a524);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a560);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813a590, &rules) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a598);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_0813a5c8, &init_timeout) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a5d8);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_0813a610, &max_timeout) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a61c);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_0813a654, &fin_timeout) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a660);
        return 1;
    }
    if (StarRec_PAL_strcmp(rules, s_08139784) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a698);
        rules = s_08139784;
    }
    if (StarRec_PAL_MutexWait(enroll->f80) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d0c);
    text = VoiceEnroll(enroll, rules, *init_timeout, *max_timeout, *fin_timeout);
    if (text == 0) {
        GCFStruct_FreeGCFStruct(resp);
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a7e0);
        return 1;
    }
    if (StarRec_PAL_strcmp(text, s_081364d4) == 0) {
        if (enroll->f60 != 0) {
            GCFStruct_FreeGCFStruct(enroll->f60);
            enroll->f60 = 0;
            if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a800);
            return 1;
        }
        enroll->f60 = resp;
        resp = 0;
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
        return 0;
    }
    if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a4a8);
    if (GCFStruct_AppendIdentFV(resp, s_08139dd4, text) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a844);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813a884);
        return 1;
    }
    return 0;
}
