/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int SSVERulePatternList_RemoveVEPrompt(void *list, const char *name) __asm__("FUN_08070c50");
int DSR_DeletePrompt(void *data, struct GCFStruct *msg) __asm__("FUN_0806a5ec");

extern char s_081364d4[], s_081364dc[], s_08136ca4[], s_08137238[], s_08138cc8[], s_08139784[], s_0813b26c[],
    s_0813b29c[], s_0813b2cc[], s_0813b2f4[], s_0813b324[], s_0813b32c[], s_0813b360[], s_0813b380[], s_0813b394[],
    s_0813b3c4[], s_0813b3e4[], s_0813b3f4[], s_0813b434[];

static inline const char *DeletePrompt(struct SSDsrEnroll *enroll, const char *prompt)
{
    char *path = 0;

    if (prompt == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08138cc8, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b29c);
        return s_081364dc;
    }
    if ((int)SSDsr_GetF12(enroll->dsr) < 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08137238, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b29c);
        return s_081364dc;
    }
    if (StarRec_PAL_strcmp(prompt, s_08139784) == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813b360, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b29c);
        return s_081364dc;
    }
    if (SS_GetFilePath(enroll->cdispatcher, s_0813b380, prompt, &path) == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_0813b394, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b29c);
        SS_FreePath(path);
        return s_081364dc;
    }
    StarRec_PAL_MutexWait(enroll->mutex);
    if (enroll->number >= 0 && enroll->lastPattern != 0 && StarRec_PAL_strcmp(enroll->lastPattern, path) == 0) {
        StarRec_PAL_MutexSignal(enroll->mutex);
        if (SSDsrEnroll_StorePattern(enroll, enroll->number, enroll->rulename) != 1) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136ca4, path) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b29c);
            SS_FreePath(path);
            return s_081364dc;
        }
    } else {
        StarRec_PAL_MutexSignal(enroll->mutex);
        if (SSVERulePatternList_RemoveVEPrompt(enroll->patternList, path) != 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136ca4, path) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b29c);
            SS_FreePath(path);
            return s_081364dc;
        }
    }
    SS_FreePath(path);
    return s_081364d4;
}

int DSR_DeletePrompt(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *prompt = 0;
    struct GCFStruct *resp = 0;
    const char *text = 0;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b26c);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b29c);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b2cc);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b2f4);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813b324, &prompt) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b32c);
        return 1;
    }
    text = DeletePrompt(enroll, prompt);
    if (text == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b3c4);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_0813b3e4, text) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b3f4);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813b434);
        return 1;
    }
    return 0;
}
