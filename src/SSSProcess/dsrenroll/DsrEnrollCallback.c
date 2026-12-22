/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SSDsr_SetTimer(void *dsr, void *call, void *arg) __asm__("FUN_080e6698");
int SSDsr_SetRecogFinished(void *dsr, int finished, void *result) __asm__("FUN_080e6580");
int SSDsr_SendClosed(void *dsr) __asm__("FUN_080e8a28");
int SSDsr_SendConfirmed(void *dsr) __asm__("FUN_080e8ab4");
int SSDsr_SendDetected(void *dsr) __asm__("FUN_080e8b68");
void DsrEnrollCallback(void *handle, int type, unsigned short *result, void *data) __asm__("FUN_0806920c");

extern char s_081364d4[], s_081364dc[], s_0813981c[], s_08139870[], s_081398c4[], s_08139904[], s_08139948[],
    s_08139984[], s_081399c0[], s_08139a14[], s_08139a68[], s_08139ab8[], s_08139b00[], s_08139b18[], s_08139b60[],
    s_08139b80[], s_08139b98[], s_08139be8[], s_08139c34[], s_08139c50[], s_08139c74[], s_08139cb4[], s_08139d0c[],
    s_08139d40[], s_08139d7c[], s_08139dd4[], s_08139de0[], s_08139e2c[], s_08139e80[];

void DsrEnrollCallback(void *handle, int type, unsigned short *result, void *data)
{
    struct SSDsrEnroll *enroll;
    const char *text;

    if (data == 0)
        return;
    enroll = data;
    if (enroll->cdispatcher == 0)
        return;
    if (enroll->f72 == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813981c);
        return;
    }
    if (enroll->f80 == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139870);
        return;
    }
    if (SSDsr_GetF12(enroll->dsr) != handle) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081398c4);
        return;
    }
    if (result == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139904);
        return;
    }
    if (StarRec_PAL_MutexWait(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139948);
    if (enroll->f120 != 1) {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139984);
        return;
    }
    switch (*result) {
    case 1:
        if (SSDsr_SendDetected(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081399c0);
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
        return;
    case 11:
        if (SSDsr_SendConfirmed(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139a14);
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
        return;
    case 7:
        text = s_081364d4;
        if (SSDsr_SendDetected(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081399c0);
        if (SSDsr_SendConfirmed(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139a14);
        if (SSDsr_SendClosed(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139a68);
        if (SSDsr_SetRecogFinished(enroll->dsr, 1, result) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139ab8);
        break;
    case 8:
        text = s_08139b00;
        if (SSDsr_SendClosed(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139a68);
        if (SSDsr_SetRecogFinished(enroll->dsr, 1, result) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139b18);
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08139b60, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139c74);
        break;
    case 9:
        text = s_08139b80;
        if (SSDsr_SendDetected(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139b98);
        if (SSDsr_SendClosed(enroll->dsr) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139be8);
        if (SSDsr_SetRecogFinished(enroll->dsr, 1, result) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139ab8);
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08139c34, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139c74);
        break;
    default:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08139c50, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139c74);
        break;
    }
    if (SSDsr_SetTimer(enroll->dsr, 0, 0) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139cb4);
    if (StarRec_PAL_MutexWait(enroll->f80) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d0c);
    if (enroll->f60 == 0) {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d7c);
        return;
    }
    enroll->f120 = 2;
    if (GCFStruct_AppendIdentFV(enroll->f60, s_08139dd4, text) != 0) {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139de0);
        GCFStruct_FreeGCFStruct(enroll->f60);
        enroll->f60 = 0;
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139e2c);
        return;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, enroll->f60) != 0) {
        if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139de0);
        GCFStruct_FreeGCFStruct(enroll->f60);
        enroll->f60 = 0;
        if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139e80);
        return;
    }
    enroll->f60 = 0;
    if (StarRec_PAL_MutexSignal(enroll->f80) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
    if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08139d40);
}
