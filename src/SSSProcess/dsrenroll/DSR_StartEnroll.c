/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

void *internStarRec_PAL_malloc(int size);
int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *dst, const char *src);
const char *playerIsTep(const char *name) __asm__("FUN_080654d0");
int playerIsVepFile(const char *name) __asm__("FUN_08065504");
char *SSVERulePatternList_GetPatternfile4VERule(void *list, const char *rulename) __asm__("FUN_0806ff4c");
int DSR_GetParam(void *handle, int id, ...) __asm__("FUN_080aacb0");
int DsrF_StartEnroll(void *handle, const char *rulename, int pattern_nr) __asm__("FUN_080af564");
int DSR_StartEnroll(void *data, struct GCFStruct *msg) __asm__("FUN_08067bc4");

extern char s_08136344[], s_0813644c[], s_08136490[], s_081364d4[], s_081364dc[], s_0813650c[], s_08136bf8[],
    s_081373b0[], s_081388b8[], s_081388e8[], s_08138914[], s_0813893c[], s_0813896c[], s_081389a0[], s_081389d4[],
    s_081389fc[], s_08138a1c[], s_08138a44[], s_08138a68[], s_08138a9c[], s_08138ad8[], s_08138b10[], s_08138b28[],
    s_08138b48[], s_08138b5c[], s_08138b9c[];

static inline const char *StartEnroll(struct SSDsrEnroll *enroll, const char *rulename, int pattern_nr)
{
    const char *text = s_081364dc;
    char *patternname;
    int rc;

    if (enroll == 0)
        return text;
    if (enroll->f72 == 0)
        return text;
    if (rulename == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136490, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
        return text;
    }
    if (StarRec_PAL_MutexWait(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081389d4);
    if (enroll->f120 == 1) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_081389fc, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
        return text;
    }
    if (StarRec_PAL_MutexSignal(enroll->f72) != 0)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08138a1c);
    if (playerIsTep(rulename) != 0) {
        if (pattern_nr < 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08138a44, 0) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
            return text;
        }
        patternname = SSVERulePatternList_GetPatternfile4VERule(enroll->patternList, rulename);
        if (patternname == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08138a68, 0) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
            return text;
        }
        if (enroll->patternname != 0)
            internStarRec_PAL_free(enroll->patternname);
        enroll->patternname = internStarRec_PAL_malloc(StarRec_PAL_strlen(patternname) + 1);
        if (enroll->patternname == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_081373b0, 0) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
            return s_081364dc;
        }
        if (StarRec_PAL_strcpy(enroll->patternname, patternname) == 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08138a9c);
            return s_081364dc;
        }
    } else {
        if (playerIsVepFile(rulename) == 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136bf8, 0) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
            return text;
        }
        if (DSR_GetParam(SSDsr_GetF12(enroll->dsr), 520, rulename, &pattern_nr) != 0) {
            if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
                CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
            return text;
        }
    }
    if (enroll->enrollRule != 0)
        internStarRec_PAL_free(enroll->enrollRule);
    enroll->enrollRule = internStarRec_PAL_malloc(StarRec_PAL_strlen(rulename) + 1);
    if (enroll->enrollRule == 0) {
        if (SSDsr_SetErrorMsg(enroll->dsr, s_081373b0, 0) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
        return s_081364dc;
    }
    if (StarRec_PAL_strcpy(enroll->enrollRule, rulename) == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08138ad8);
        return s_081364dc;
    }
    enroll->f40 = pattern_nr;
    rc = DsrF_StartEnroll(SSDsr_GetF12(enroll->dsr), rulename, pattern_nr);
    switch (rc) {
    case 0:
        text = s_081364d4;
        break;
    case 51:
        text = s_08138b10;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
        break;
    default:
        text = s_081364dc;
        if (SSDsr_SetErrorMsg(enroll->dsr, s_08136344, DSR_GetErrorText(SSDsr_GetF12(enroll->dsr))) != 1)
            CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
    }
    return text;
}

int DSR_StartEnroll(void *data, struct GCFStruct *msg)
{
    struct SSDsrEnroll *enroll = 0;
    const char *rulename = 0;
    int *pattern_nr = 0;
    struct GCFStruct *resp = 0;
    const char *text;

    if (data == 0)
        return 1;
    enroll = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081388b8);
        return 1;
    }
    if (SSDsr_SetErrorMsg(enroll->dsr, 0, 0) != 1)
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081388e8);
    if (msg->type != 1) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08138914);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813893c);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_0813644c, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_0813896c);
        return 1;
    }
    if (GCFStruct_GetInteger(msg, s_0813650c, &pattern_nr) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_081389a0);
        return 1;
    }
    text = StartEnroll(enroll, rulename, *pattern_nr);
    if (text == 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08138b28);
        return 1;
    }
    if (GCFStruct_AppendIdentFV(resp, s_08138b48, text) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08138b5c);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(enroll->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08138b9c);
        return 1;
    }
    return 0;
}
