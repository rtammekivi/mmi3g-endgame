/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "response.h"

int CDispatcher_SendMsg2Router(void *cdispatcher, void *msg);
void internStarRec_PAL_free(void *p);
int BuildAndSendGetRecResultResp(void *cdispatcher, unsigned int status, struct GCFStruct *msg) __asm__("FUN_08070f58");

extern char s_08143884[], s_081438b8[], s_081438c8[], s_081438dc[], s_081438e8[], s_081438f0[], s_081438fc[],
    s_08143908[], s_08143920[], s_0814393c[];

int BuildAndSendGetRecResultResp(void *cdispatcher, unsigned int status, struct GCFStruct *msg)
{
    struct GCFMessage *gcf = 0;
    void *to = 0;
    void *from = 0;
    void *out = 0;
    struct GCFFV *fv = 0;
    struct GCFFV *list = 0;
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08143884);
        ret = 0;
    } else if (GCFStruct_Init((struct GCFStruct **)&gcf) != 0) {
        ret = 0;
    } else if (GCFStruct_AddGCFAddr(&to, *(void **)msg->from) != 0) {
        ret = 0;
    } else if (GCFStruct_AddGCFAddr(&from, *(void **)msg->to) != 0) {
        ret = 0;
    } else if (gcf != 0) {
        gcf->gcf.id = msg->id;
        gcf->gcf.type = 2;
        gcf->gcf.to = to;
        gcf->gcf.from = from;
    } else {
        ret = 0;
    }
    if (ret == 1) {
        if (gcf != 0) {
            if (GCFStruct_InitFV(&gcf->values, s_081438b8) != 0)
                ret = 0;
            else if (GCFStruct_GetNextFV4Name(gcf->values, s_081438b8, &list) != 0)
                ret = 0;
            else {
                list->value.list = 0;
                list->type = 5;
            }
        }
    }
    if (ret == 1) {
        if (GCFStruct_InitFV(&fv, s_081438c8) != 0) {
            ret = 0;
        } else if (GCFStruct_SetFV_Value(fv, 3, 0) != 0 || GCFStruct_AppendFV(&gcf->gcf, fv) != 0) {
            GCFStruct_FreeFV(fv);
            ret = 0;
        }
        if (ret == 1) {
            fv = 0;
            if (GCFStruct_InitFV(&fv, s_081438dc) == 0) {
                switch (status) {
                case 1:
                    if (GCFStruct_SetFV_Value(fv, 1, s_081438e8) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 0;
                    }
                    break;
                case 2:
                    if (GCFStruct_SetFV_Value(fv, 1, s_081438f0) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 0;
                    }
                    break;
                case 3:
                    if (GCFStruct_SetFV_Value(fv, 1, s_081438fc) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 0;
                    }
                    break;
                case 4:
                    if (GCFStruct_SetFV_Value(fv, 1, s_08143908) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 0;
                    }
                    break;
                case 5:
                    if (GCFStruct_SetFV_Value(fv, 1, s_08143920) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 0;
                    }
                    break;
                case 6:
                    if (GCFStruct_SetFV_Value(fv, 1, s_0814393c) != 0) {
                        GCFStruct_FreeFV(fv);
                        ret = 0;
                    }
                    break;
                case 0:
                    GCFStruct_FreeFV(fv);
                    ret = 0;
                    break;
                }
            } else {
                GCFStruct_FreeFV(fv);
                ret = 0;
            }
            if (GCFStruct_AppendFV(&gcf->gcf, fv) != 0) {
                GCFStruct_FreeFV(fv);
                ret = 0;
            }
            if (ret == 1) {
                if (GCFCreator_Create(&gcf->gcf, &out) != 0)
                    ret = 0;
                else
                    ret = CDispatcher_SendMsg2Router(cdispatcher, out) == 0;
            }
        }
    }
    if (gcf != 0) {
        if (GCFStruct_FreeGCFStruct(&gcf->gcf) != 0)
            ret = 0;
    }
    if (out != 0)
        internStarRec_PAL_free(out);
    return ret;
}
