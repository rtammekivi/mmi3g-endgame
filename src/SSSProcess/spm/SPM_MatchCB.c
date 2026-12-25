/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-delete-null-pointer-checks */
#include "response.h"

int StarRec_PAL_atoi32(const char *s);
int SPMMsgAddStringListParam(struct SPMMsg *msg, const char *name, struct SPMMsgString *strings) __asm__("FUN_0808140c");
int SPMMsg_AppendString(struct SPMMsgString *list, const char *str) __asm__("FUN_080817e0");
int SPMCheckSCL(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078bb4");
int SCLList_Contains(void *lists, const char *name) __asm__("FUN_08084210");
int SPMSCLBuffCheckElem(void *matcher, const char *name) __asm__("FUN_0807933c");
int SPMMatchGetResBuffer(void *matcher, void **buffer) __asm__("FUN_08080958");
int SPMResBuffer_GetCount(void *buffer, int *count) __asm__("FUN_08082190");
int SPM_MatchCB(void *data, struct GCFStruct *msg) __asm__("FUN_08072758");

extern char s_08143a28[], s_081443b8[], s_081448a0[], s_08144a9c[], s_08144b5c[], s_08144b70[], s_081450d8[],
    s_08145104[], s_0814512c[], s_08145154[], s_08145190[], s_081451c8[], s_08145208[], s_08145230[], s_08145270[],
    s_08145298[], s_081452e8[], s_081452f4[], s_08145338[], s_0814536c[], s_081453a0[], s_081453d0[], s_081453f8[],
    s_08145434[], s_08145470[], s_081454b4[], s_081454f8[], s_08145538[], s_08145580[], s_081455c8[], s_081455f4[];

static inline int CreateMatchMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out)
{
    struct SPMMsg *msg = 0;
    char *sep;
    const char *name = 0;
    struct GCFFV *results = 0;
    char *path = 0;
    int ret = 1;
    struct SPMMsgString *strings = 0;
    int nAltern = 0;
    void *buffer = 0;
    struct GCFFV *entry;
    int count = 0;
    int err = 0;
    int res = 0;
    struct GCFStruct *resp = 0;

    if (GCFStruct_GetString(gcf, s_081448a0, &name) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081451c8);
        ret = 6;
    } else if (StarRec_PAL_strcmp(s_081443b8, name) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145208);
        ret = 4;
    } else {
        sep = StarRec_PAL_strchr(name, '>');
        if (sep != 0) {
            *sep = 0;
            nAltern = StarRec_PAL_atoi32(sep + 1);
        }
        if (SPMCheckSCL(spm->cdispatcher, name, &path) != 1 && SCLList_Contains(spm->lists, name) != 1 &&
            SPMSCLBuffCheckElem(spm->matcher, name) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145230);
            if (dynstring_reset(spm->text) != 0)
                CDispatcher_SendError2Router(spm->cdispatcher, s_08145270);
            else if (dynstring_append(spm->text, s_08145298, path, name) == 0)
                CDispatcher_SendError2Router(spm->cdispatcher, *spm->text);
            ret = 4;
        }
    }
    if (ret == 1 && gcf != 0 && spm != 0) {
        if (GCFStruct_GetNextFV4Name(((struct GCFMessage *)gcf)->values, s_081452e8, &results) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081452f4);
            ret = 6;
        } else {
            if ((strings = SPMMsg_NewString()) == 0) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_0814536c);
                ret = 6;
            } else if (SPMMatchGetResBuffer(spm->matcher, &buffer) != 1) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08145338);
                ret = 6;
            } else if (SPMResBuffer_GetCount(buffer, &count) != 1) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_0814536c);
                ret = 6;
            } else {
                entry = results->value.list;
                if (entry == 0) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_081453a0);
                    ret = 6;
                }
                while (entry != 0 && ret == 1) {
                    const char *str = entry->value.str;

                    if (StarRec_PAL_strcmp(str, s_081443b8) == 0) {
                        CDispatcher_SendError2Router(spm->cdispatcher, s_081453d0);
                        ret = 6;
                    } else if (SPMMsg_AppendString(strings, str) != 1) {
                        CDispatcher_SendError2Router(spm->cdispatcher, s_081453f8);
                        ret = 6;
                    }
                    entry = entry->next;
                }
            }
            if (ret != 1 && strings != 0)
                SPMMsg_FreeStrings(&strings);
        }
    }
    if (ret == 1 && spm != 0) {
        if (SPMConvert_InitResponse(&resp, gcf) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144a9c);
            ret = 6;
        }
    }
    if (ret == 1 && spm != 0) {
        if ((msg = SPMMsg_Create(0)) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145434);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringListParam(msg, s_081452e8, strings) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145470);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringParam(msg, s_081448a0, name) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081454b4);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08143a28, nAltern) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081454f8);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddGCFParam(msg, s_08144b5c, resp) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08145538);
            ret = 6;
        } else if (path == 0) {
            if (SPMMsgAddStringParam(msg, s_08144b70, s_081443b8) != 1) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08145580);
                ret = 6;
            }
        } else {
            if (SPMMsgAddStringParam(msg, s_08144b70, path) != 1) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08145580);
                ret = 6;
            }
        }
    }
    if (ret != 1 && msg != 0)
        SPMMsg_Free(&msg);
    if (path != 0)
        internStarRec_PAL_free(path);
    if (out != 0)
        *out = msg;
    return ret;
}

int SPM_MatchCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    int status;
    void *matcher = 0;
    struct SPMMsg *threadMsg = 0;
    int ret = 0;
    int failed = 0;

    if (spm == 0 || msg == 0)
        return 1;
    matcher = spm->matcher;
    if (matcher == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081450d8);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145104);
    } else if (SPMCheck_GetState(matcher) == 2) {
        if (BuildAndSendSimpleResp(spm->cdispatcher, 2, msg) != 1)
            ret = 1;
    } else if (SPMCheck_GetState(matcher) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814512c);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (SPMMatch_SetAbortFlag(spm->matcher, 0) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145154);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (SPMMatch_ResetAbort(spm->matcher) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145190);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if ((status = CreateMatchMessage(spm, msg, &threadMsg)) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081455c8);
        failed = 1;
        if (BuildAndSendSimpleResp(spm->cdispatcher, status, msg) != 1)
            ret = 1;
    } else if (MsgQueue_SendMsg(SPMMatch_GetQueue(matcher), threadMsg, 0) != 0) {
        failed = 1;
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher)) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081455f4);
        ret = 1;
    }
    if (failed == 1 && threadMsg != 0)
        SPMMsg_Free(&threadMsg);
    return ret;
}
