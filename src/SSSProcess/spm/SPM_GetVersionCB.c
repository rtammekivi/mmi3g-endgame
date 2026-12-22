/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

int GCFStruct_InitFV(void *fv, const char *name);
int GCFStruct_InitListFV(void *fv, const char *name);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_SetFV_Value(void *fv, int type, const char *value);
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *fv);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int GCFCreator_Create(struct GCFStruct *gcf, void **msg);
int SPM_GetVersionCB(void *data, struct GCFStruct *msg) __asm__("FUN_08074088");

struct GCFListFV {
    int f0[4];
    int type;
    void *value;
};

extern char s_08144b5c[], s_08146888[], s_0814689c[], s_081468b0[], s_081468c4[], s_0814690c[], s_0814694c[],
    s_08146984[], s_081469b8[], s_081469f4[], s_08146a24[], s_08146a54[];

static inline int BuildAndSendGetVersResp(void *cdispatcher, unsigned status, struct GCFStruct *msg)
{
    int ret = 1;
    struct GCFStruct *gcf = 0;
    struct GCFListFV *list = 0;
    struct GCFListFV *entry = 0;
    void *to = 0;
    void *from = 0;
    void *out = 0;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08146a24);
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
        if (GCFStruct_InitListFV(&list, s_0814689c) != 0) {
            ret = 0;
            GCFStruct_FreeFV(list);
            list = 0;
        } else if (GCFStruct_InitListFV(&entry, 0) != 0) {
            ret = 0;
            GCFStruct_FreeFV(entry);
            entry = 0;
        } else {
            entry->value = 0;
            entry->type = 5;
            if (GCFStruct_AppendListFV(list, entry) != 0) {
                ret = 0;
                GCFStruct_FreeFV(entry);
                entry = 0;
            } else if (GCFStruct_AppendFV(gcf, list) != 0) {
                ret = 0;
                GCFStruct_FreeFV(list);
                list = 0;
            }
        }
    }
    if (ret == 1) {
        entry = 0;
        list = 0;
        if (GCFStruct_InitListFV(&list, s_08146888) != 0) {
            ret = 0;
            GCFStruct_FreeFV(list);
            list = 0;
        } else if (GCFStruct_InitListFV(&entry, 0) != 0) {
            ret = 0;
            GCFStruct_FreeFV(entry);
            entry = 0;
        } else {
            entry->value = 0;
            entry->type = 5;
            if (GCFStruct_AppendListFV(list, entry) != 0) {
                ret = 0;
                GCFStruct_FreeFV(entry);
                entry = 0;
            } else if (GCFStruct_AppendFV(gcf, list) != 0) {
                ret = 0;
                GCFStruct_FreeFV(list);
                list = 0;
            }
        }
    }
    if (ret == 1) {
        list = 0;
        if (GCFStruct_InitFV(&list, s_081468b0) != 0) {
            ret = 0;
            GCFStruct_FreeFV(list);
        } else {
            switch (status) {
            case 1:
                if (GCFStruct_SetFV_Value(list, 1, s_08146a54) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(list);
                }
                break;
            case 2:
            case 6:
                if (GCFStruct_SetFV_Value(list, 1, s_081468c4) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(list);
                }
                break;
            default:
                ret = 0;
                GCFStruct_FreeFV(list);
                break;
            }
        }
        if (GCFStruct_AppendFV(gcf, list) != 0) {
            ret = 0;
            GCFStruct_FreeFV(list);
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

int SPM_GetVersionCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    int ret = 0;
    int status = 1;
    struct SPMMsg *threadMsg = 0;
    struct GCFStruct *resp = 0;

    if (spm == 0 || msg == 0) {
        ret = 1;
    } else if (SPMCheck_GetState(spm->matcher) == 2) {
        status = 2;
    } else if ((threadMsg = SPMMsg_Create(9)) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814690c);
        status = 6;
    } else if (SPMInitResponse(&resp, msg) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814694c);
        status = 6;
    } else if (SPMMsgAddGCFParam(threadMsg, s_08144b5c, resp) != 1) {
        SPMFreeResponse(&resp);
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146984);
        status = 6;
    } else if (MsgQueue_SendMsg(SPMMatch_GetQueue(spm->matcher), threadMsg, 0) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081469b8);
        status = 6;
    } else if (StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher)) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081469f4);
        status = 6;
        ret = 1;
    }
    if (status != 1) {
        if (threadMsg != 0)
            SPMMsg_Free(&threadMsg);
        if (spm != 0) {
            if (BuildAndSendGetVersResp(spm->cdispatcher, status, msg) != 1)
                ret = 1;
        }
    }
    return ret;
}
