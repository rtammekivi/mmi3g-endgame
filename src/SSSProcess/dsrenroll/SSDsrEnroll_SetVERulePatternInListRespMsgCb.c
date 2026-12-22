/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int GCFStruct_GetIdentifier(struct GCFStruct *gcf, const char *name, const char **value);
int SSDsrEnroll_SetVERulePatternInListRespMsgCb(void *data, struct GCFStruct *msg) __asm__("FUN_0806b654");

extern char s_081364d4[], s_081364dc[], s_08137180[], s_0813cd20[], s_0813cd7c[], s_0813cde8[], s_0813ce54[],
    s_0813ced0[], s_0813ced8[], s_0813cf3c[], s_0813cf5c[], s_0813cfcc[];

int SSDsrEnroll_SetVERulePatternInListRespMsgCb(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *error = 0;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cd20);
        if (StarRec_PAL_MutexWait(enroll->f76) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cd7c);
        enroll->f92[0] = 0;
        if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cde8);
        return 1;
    }
    if (StarRec_PAL_MutexWait(enroll->f76) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cd7c);
    if (enroll->f92[0] == 1) {
        if (enroll->f56 == 0) {
            enroll->f92[0] = 0;
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cde8);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ce54);
            return 1;
        }
        if (GCFStruct_GetIdentifier(msg, s_0813ced0, &error) != 0) {
            enroll->f92[0] = 0;
            GCFStruct_FreeGCFStruct(enroll->f56);
            enroll->f56 = 0;
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cde8);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813ced8);
            return 1;
        }
        if (StarRec_PAL_strcmp(error, s_0813cf3c) != 0) {
            if (GCFStruct_AppendIdentFV(enroll->f56, s_08137180, s_081364dc) != 0) {
                enroll->f92[0] = 0;
                GCFStruct_FreeGCFStruct(enroll->f56);
                enroll->f56 = 0;
                if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cde8);
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cf5c);
                return 1;
            }
        } else {
            if (GCFStruct_AppendIdentFV(enroll->f56, s_08137180, s_081364d4) != 0) {
                enroll->f92[0] = 0;
                GCFStruct_FreeGCFStruct(enroll->f56);
                enroll->f56 = 0;
                if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
                    CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cde8);
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cf5c);
                return 1;
            }
        }
        if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, enroll->f56) != 0) {
            enroll->f92[0] = 0;
            GCFStruct_FreeGCFStruct(enroll->f56);
            enroll->f56 = 0;
            if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cde8);
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cfcc);
            return 1;
        }
        enroll->f56 = 0;
    }
    enroll->f92[0] = 0;
    if (StarRec_PAL_MutexSignal(enroll->f76) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813cde8);
    return 0;
}
