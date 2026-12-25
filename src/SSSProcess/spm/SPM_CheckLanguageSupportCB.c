/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "response.h"

int SPMMsgAddStringListParam(struct SPMMsg *msg, const char *name, struct SPMMsgString *strings)
    __asm__("FUN_0808140c");
int SPMMsg_AppendString(struct SPMMsgString *list, const char *str) __asm__("FUN_080817e0");
int SPM_CheckLanguageSupportCB(void *data, struct GCFStruct *msg) __asm__("FUN_080743ec");

extern char s_081438dc[], s_081438e8[], s_081438f0[], s_081438fc[], s_08143908[], s_08143920[], s_0814393c[],
    s_08144b5c[], s_08146a5c[], s_08146aa0[], s_08146aac[], s_08146af4[], s_08146b30[], s_08146b5c[], s_08146ba0[],
    s_08146be0[], s_08146c20[], s_08146c70[], s_08146c80[], s_08146cc4[], s_08146d04[], s_08146d4c[], s_08146d88[],
    s_08146dc0[];

static inline int CreateGetLanguagesMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out)
{
    struct SPMMsg *msg = 0;
    struct GCFStruct *resp = 0;
    struct SPMMsgString *strings = 0;
    int ret = 1;
    struct GCFFV *languages = 0;
    struct GCFFV *entry;
    int count = 0;

    if (spm == 0) {
        ret = 6;
    } else if (gcf == 0) {
        ret = 6;
    } else if (GCFStruct_GetNextFV4Name(((struct GCFMessage *)gcf)->values, s_08146aa0, &languages) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146aac);
        ret = 6;
    } else {
        if ((strings = SPMMsg_NewString()) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146af4);
            ret = 6;
        } else {
            entry = languages->value.list;
            while (entry != 0 && ret == 1) {
                if (*entry->value.str == 0) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08146b30);
                    ret = 6;
                } else if (SPMMsg_AppendString(strings, entry->value.str) != 1) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08146b5c);
                    ret = 6;
                } else {
                    count++;
                }
                entry = entry->next;
            }
        }
        if (ret != 1 && strings != 0)
            SPMMsg_FreeStrings(&strings);
    }
    if (ret == 1 && spm != 0) {
        if (SPMConvert_InitResponse(&resp, gcf) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146ba0);
            ret = 6;
        } else if ((msg = SPMMsg_Create(11)) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146be0);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddGCFParam(msg, s_08144b5c, resp) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146c20);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddIntParam(msg, s_08146c70, count) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146c80);
            SPMConvert_FreeResponse(&resp);
            ret = 6;
        } else if (SPMMsgAddStringListParam(msg, s_08146aa0, strings) != 1) {
            ret = 6;
        }
    }
    if (ret != 1 && msg != 0)
        SPMMsg_Free(&msg);
    if (out != 0)
        *out = msg;
    return ret;
}

static inline int BuildAndSendCheckLanguageResp(void *cdispatcher, int status, struct GCFStruct *msg)
{
    struct GCFStruct *gcf = 0;
    void *to = 0;
    void *from = 0;
    int ret = 1;
    void *out = 0;
    struct GCFFV *fv = 0;
    struct GCFFV *languages = 0;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08146d88);
        ret = 0;
    } else if (GCFStruct_Init(&gcf) != 0) {
        ret = 0;
    } else if (GCFStruct_AddGCFAddr(&to, *(void **)msg->from) != 0) {
        ret = 0;
    } else if (GCFStruct_AddGCFAddr(&from, *(void **)msg->to) != 0) {
        ret = 0;
    } else if (gcf != 0) {
        gcf->id = msg->id;
        gcf->type = 2;
        gcf->to = to;
        gcf->from = from;
    } else {
        ret = 0;
    }
    if (ret == 1) {
        if (gcf != 0) {
            if (GCFStruct_InitFV(&((struct GCFMessage *)gcf)->values, s_08146dc0) != 0 ||
                GCFStruct_GetNextFV4Name(((struct GCFMessage *)gcf)->values, s_08146dc0, &languages) != 0) {
                ret = 0;
            } else {
                languages->value.list = 0;
                languages->type = 5;
            }
        }
    }
    if (ret == 1) {
        fv = 0;
        if (GCFStruct_InitFV(&fv, s_081438dc) != 0) {
            ret = 0;
            GCFStruct_FreeFV(fv);
        } else {
            switch (status) {
            case 1:
                if (GCFStruct_SetFV_Value(fv, 1, s_081438e8) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(fv);
                }
                break;
            case 2:
                if (GCFStruct_SetFV_Value(fv, 1, s_081438f0) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(fv);
                }
                break;
            case 3:
                if (GCFStruct_SetFV_Value(fv, 1, s_081438fc) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(fv);
                }
                break;
            case 4:
                if (GCFStruct_SetFV_Value(fv, 1, s_08143908) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(fv);
                }
                break;
            case 5:
                if (GCFStruct_SetFV_Value(fv, 1, s_08143920) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(fv);
                }
                break;
            case 6:
                if (GCFStruct_SetFV_Value(fv, 1, s_0814393c) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(fv);
                }
                break;
            case 0:
                ret = 0;
                GCFStruct_FreeFV(fv);
                break;
            }
        }
        if (GCFStruct_AppendFV(gcf, fv) != 0) {
            ret = 0;
            GCFStruct_FreeFV(fv);
        }
    }
    if (ret == 1) {
        if (GCFCreator_Create(gcf, &out) != 0)
            ret = 0;
        else
            ret = CDispatcher_SendMsg2Router(cdispatcher, out) == 0;
    }
    if (gcf != 0) {
        if (GCFStruct_FreeGCFStruct(gcf) != 0)
            ret = 0;
    }
    if (out != 0)
        internStarRec_PAL_free(out);
    return ret;
}

int SPM_CheckLanguageSupportCB(void *data, struct GCFStruct *msg)
{
    int ret = 0;
    struct SPMMsg *threadMsg = 0;
    struct SPM *spm = data;
    int status = 1;

    if (spm == 0 || msg == 0) {
        ret = 1;
    } else if (SPMConvert_GetState(spm->converter) == 2) {
        status = 2;
    } else if (SPMConvert_GetState(spm->converter) == 0) {
        status = 6;
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146a5c);
    } else if ((status = CreateGetLanguagesMessage(spm, msg, &threadMsg)) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146cc4);
        status = 6;
    } else if (MsgQueue_SendMsg(SPMConvert_GetQueue(spm->converter), threadMsg, 0) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146d04);
        status = 6;
    } else if (StarRec_PAL_SemaWait(SPMConvert_GetDoneSema(spm->converter)) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146d4c);
        status = 6;
        ret = 1;
    }
    if (status != 1) {
        if (threadMsg != 0)
            SPMMsg_Free(&threadMsg);
        if (spm != 0) {
            if (BuildAndSendCheckLanguageResp(spm->cdispatcher, status, msg) != 1)
                ret = 1;
        }
    }
    return ret;
}
