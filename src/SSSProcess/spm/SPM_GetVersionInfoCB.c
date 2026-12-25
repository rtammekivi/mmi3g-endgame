/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "response.h"

int SPMCheckConfMatrix(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078a8c");
int ReadConfMatrix(const char *path, void **matrix) __asm__("FUN_08070e54");
int SPM_GetVersionInfoCB(void *data, struct GCFStruct *msg) __asm__("FUN_08073b50");

extern char s_08143978[], s_08144368[], s_08144b5c[], s_08146510[], s_08146540[], s_08146574[], s_081465b8[],
    s_081465e8[], s_0814665c[], s_08146688[], s_081466bc[], s_08146700[], s_08146754[], s_081467a4[], s_081467e0[],
    s_08146820[], s_08146854[], s_08146888[], s_0814689c[], s_081468b0[], s_081468c4[], s_081468d0[];

static inline int CreateGetVersionInfoMessage(struct SPM *spm, struct GCFStruct *gcf, struct SPMMsg **out)
{
    struct SPMMsg *msg = 0;
    int ret = 1;
    int *matrixNo = 0;
    struct GCFStruct *resp = 0;

    if (spm == 0) {
        ret = 6;
    } else if (GCFStruct_GetInteger(gcf, s_08143978, &matrixNo) != 0) {
        ret = 6;
    } else if (SPMConvert_InitResponse(&resp, gcf) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081466bc);
        ret = 6;
    } else if ((msg = SPMMsg_Create(8)) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146700);
        SPMConvert_FreeResponse(&resp);
        ret = 6;
    } else if (SPMMsgAddGCFParam(msg, s_08144b5c, resp) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146754);
        SPMConvert_FreeResponse(&resp);
        ret = 6;
    } else if (SPMMsgAddIntParam(msg, s_08143978, *matrixNo) != 1) {
        ret = 6;
    }
    if (out != 0)
        *out = msg;
    return ret;
}

static inline int BuildAndSendGetVersInfoResp(void *cdispatcher, int status, struct GCFStruct *msg)
{
    int ret = 1;
    struct GCFStruct *gcf = 0;
    void *to = 0;
    void *from = 0;
    void *out = 0;
    struct GCFFV *fv = 0;
    struct GCFFV *list = 0;
    struct GCFFV *entry = 0;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08146854);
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
    if (ret == 1 && gcf != 0) {
        if (GCFStruct_InitListFV(&list, s_08146888) != 0) {
            ret = 0;
        } else if (GCFStruct_InitListFV(&entry, 0) != 0) {
            ret = 0;
        } else {
            entry->value.list = 0;
            entry->type = 5;
            if (GCFStruct_AppendListFV(list, entry) != 0)
                ret = 0;
            else
                ret = GCFStruct_AppendFV(gcf, list) == 0;
        }
    }
    if (ret == 1 && gcf != 0) {
        list = 0;
        entry = 0;
        if (GCFStruct_InitListFV(&list, s_0814689c) != 0) {
            ret = 0;
        } else if (GCFStruct_InitListFV(&entry, 0) != 0) {
            ret = 0;
        } else {
            entry->value.list = 0;
            entry->type = 5;
            if (GCFStruct_AppendListFV(list, entry) != 0)
                ret = 0;
            else
                ret = GCFStruct_AppendFV(gcf, list) == 0;
        }
    }
    if (ret == 1) {
        fv = 0;
        if (GCFStruct_InitFV(&fv, s_081468b0) != 0) {
            ret = 0;
            GCFStruct_FreeFV(fv);
        } else {
            switch (status) {
            case 2:
            case 6:
                if (GCFStruct_SetFV_Value(fv, 1, s_081468c4) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(fv);
                }
                break;
            default:
                ret = 0;
                GCFStruct_FreeFV(fv);
                break;
            }
        }
    }
    if (ret == 1) {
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
    if (ret != 1) {
        if (list != 0) {
            GCFStruct_FreeFV(list);
            list = 0;
        }
        if (entry != 0) {
            GCFStruct_FreeFV(entry);
            list = 0;
        }
    }
    if (gcf != 0) {
        if (GCFStruct_FreeGCFStruct(gcf) != 0)
            ret = 0;
        gcf = 0;
    }
    if (out != 0)
        internStarRec_PAL_free(out);
    return ret;
}

int SPM_GetVersionInfoCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    struct SPMMsg *threadMsg = 0;
    int status = 1;
    int load = 1;
    int ret = 0;
    int state;
    const char *name = 0;
    char *path = 0;
    void *matrix = 0;

    if (spm == 0 || msg == 0)
        return 1;
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146510);
        return 0;
    }
    if (spm->matcher == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146540);
        status = 6;
    } else if ((state = SPMCheck_GetState(spm->matcher)) == 2) {
        status = 2;
    } else if (GCFStruct_GetString(msg, s_08144368, &name) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146574);
        status = 6;
    } else if (SPMCheckConfMatrix(spm->cdispatcher, name, &path) != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081465b8);
        status = 6;
    } else if (spm->confMatrixPath != 0) {
        if (StarRec_PAL_strcmp(path, spm->confMatrixPath) == 0) {
            if (spm->confMatrix == 0) {
                status = 6;
                internStarRec_PAL_free(spm->confMatrixPath);
                spm->confMatrixPath = 0;
            } else {
                load = 0;
            }
        } else if (state != 0 || SPMConvert_GetState(spm->converter) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081465e8);
            status = 6;
        } else {
            if (spm->confMatrixPath != 0) {
                internStarRec_PAL_free(spm->confMatrixPath);
                spm->confMatrixPath = 0;
            }
            if (spm->confMatrix != 0) {
                internStarRec_PAL_free(spm->confMatrix);
                spm->confMatrix = 0;
            }
        }
    }
    if (status == 1 && load) {
        if (ReadConfMatrix(path, &matrix) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_0814665c);
            status = 6;
        } else if (SPMMatch_SetConfMatrix(spm->matcher, matrix) == 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146688);
            status = 6;
        }
    }
    if (status == 1) {
        status = CreateGetVersionInfoMessage(spm, msg, &threadMsg);
        if (status != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081467a4);
            if (threadMsg != 0)
                SPMMsg_Free(&threadMsg);
            status = 6;
        } else if (MsgQueue_SendMsg(SPMMatch_GetQueue(spm->matcher), threadMsg, 0) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081467e0);
            SPMMsg_Free(&threadMsg);
            status = 6;
        } else if (StarRec_PAL_SemaWait(SPMMatch_GetDoneSema(spm->matcher)) != 0) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146820);
            status = 6;
            ret = 1;
        }
    }
    if (path != 0) {
        internStarRec_PAL_free(path);
        path = 0;
    }
    if (matrix != 0) {
        internStarRec_PAL_free(matrix);
        matrix = 0;
    }
    if (status != 1) {
        if (BuildAndSendGetVersInfoResp(spm->cdispatcher, status, msg) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_081468d0);
            ret = 1;
        }
    }
    return ret;
}
