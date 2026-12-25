/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int SPMCheckSML(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078b20");
int SPMCheckSCL(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078bb4");
int SCLList_Contains(void *lists, const char *name) __asm__("FUN_08084210");
int SPM_ConvertListCB(void *data, struct GCFStruct *msg) __asm__("FUN_08071dd4");

extern char s_08143ab8[], s_08143ac0[], s_081443b8[], s_081446bc[], s_081446f0[], s_0814471c[], s_0814474c[],
    s_0814477c[], s_081447b4[], s_081447e8[], s_081447f4[], s_08144834[], s_08144868[], s_081448a0[], s_081448b0[],
    s_081448f0[], s_08144918[], s_08144944[], s_08144954[], s_08144998[], s_081449a4[], s_081449e8[], s_081449f8[],
    s_08144a3c[], s_08144a4c[], s_08144a60[], s_08144a70[], s_08144a9c[], s_08144ad8[], s_08144b18[], s_08144b4c[],
    s_08144b5c[], s_08144b70[], s_08144b84[], s_08144bc0[], s_08144bfc[];

static inline int CreateConvertMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out)
{
    int ret = 1;
    const char *matchList = 0;
    const char *convertList = 0;
    const char *column = 0;
    const char *sortColumn = 0;
    const char *storageType = 0;
    char *matchListPath = 0;
    char *convertListPath = 0;
    int sort = 0;
    unsigned storage = 2;
    struct SPMMsg *msg = 0;
    struct GCFStruct *resp = 0;

    if (spm == 0) {
        ret = 6;
    } else if (gcf == 0) {
        ret = 6;
    } else if (GCFStruct_GetString(gcf, s_081447e8, &matchList) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081447f4);
        ret = 6;
    } else if (SPMCheckSML(spm->cdispatcher, matchList, &matchListPath) != 1) {
        if (dynstring_reset(spm->text) != 0)
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144834);
        else if (dynstring_append(spm->text, s_08144868, matchListPath) == 0)
            CDispatcher_SendError2Router(spm->cdispatcher, *spm->text);
        ret = 4;
    } else if (GCFStruct_GetString(gcf, s_081448a0, &convertList) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081448b0);
        ret = 6;
    } else if (StarRec_PAL_strcmp(s_081443b8, convertList) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081448f0);
        ret = 4;
    } else if (SPMCheckSCL(spm->cdispatcher, convertList, &convertListPath) == 1 ||
               SCLList_Contains(spm->lists, convertList) == 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08144918);
        ret = 4;
    }
    if (ret == 1 && spm != 0) {
        if (GCFStruct_GetString(gcf, s_08144944, &column) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144954);
            ret = 6;
        } else if (GCFStruct_GetIdentifier(gcf, s_08144998, &sortColumn) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081449a4);
            ret = 6;
        } else if (StarRec_PAL_strcmp(sortColumn, s_08143ab8) == 0) {
            sort = 1;
        } else if (StarRec_PAL_strcmp(sortColumn, s_08143ac0) == 0) {
            sort = 0;
        }
    }
    if (ret == 1 && spm != 0) {
        if (GCFStruct_GetIdentifier(gcf, s_081449e8, &storageType) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081449f8);
            ret = 6;
        } else if (StarRec_PAL_strcmp(storageType, s_08144a3c) == 0) {
            storage = 0;
        } else if (StarRec_PAL_strcmp(storageType, s_08144a4c) == 0) {
            storage = 1;
        } else if (StarRec_PAL_strcmp(storageType, s_08144a60) == 0) {
            storage = 2;
        } else {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144a70);
            ret = 6;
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
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144ad8);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringParam(msg, s_081447e8, matchList) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144b18);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringParam(msg, s_08144b4c, matchListPath) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144b18);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringParam(msg, s_08144944, column) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144b18);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08144998, sort) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144b18);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_081449e8, storage) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144b18);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringParam(msg, s_081448a0, convertList) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144b18);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddGCFParam(msg, s_08144b5c, resp) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08144b18);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else {
            if (storage <= 1) {
                if (SPMMsgAddStringParam(msg, s_08144b70, convertListPath) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08144b84);
                    ret = 6;
                }
            } else {
                if (SPMMsgAddStringParam(msg, s_08144b70, s_081443b8) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08144b84);
                    ret = 6;
                }
            }
        }
    }
    if (ret != 1) {
        if (msg != 0)
            SPMMsg_Free(&msg);
    }
    if (matchListPath != 0)
        internStarRec_PAL_free(matchListPath);
    if (convertListPath != 0)
        internStarRec_PAL_free(convertListPath);
    if (out != 0)
        *out = msg;
    return ret;
}

int SPM_ConvertListCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    void *converter = 0;
    struct SPMMsg *threadMsg = 0;
    int status;
    int ret = 0;

    if (spm == 0 || msg == 0)
        return 1;
    converter = spm->converter;
    if (converter == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081446bc);
        ret = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081446f0);
    } else if (SPMConvert_GetState(converter) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814471c);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (SPMConvert_GetState(converter) == 2) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814474c);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 2, msg) != 1)
            ret = 1;
    } else if (SPMConvert_SetAbortFlag(spm->converter, 0) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814477c);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (SPMConvert_SetAbort(spm->converter) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081447b4);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if ((status = CreateConvertMessage(spm, msg, &threadMsg)) != 1) {
        if (BuildAndSendSimpleResp(spm->cdispatcher, status, msg) != 1)
            ret = 1;
    } else if (MsgQueue_SendMsg(SPMConvert_GetQueue(converter), threadMsg, 0) != 0) {
        SPMMsg_Free(&threadMsg);
        CDispatcher_SendError2Router(spm->cdispatcher, s_08144bc0);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    } else if (StarRec_PAL_SemaWait(SPMConvert_GetDoneSema(spm->converter)) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08144bfc);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
    }
    return ret;
}
