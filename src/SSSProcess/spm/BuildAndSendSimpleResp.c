/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_SetFV_Value(void *fv, int type, const char *value);
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *fv);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int GCFCreator_Create(struct GCFStruct *gcf, void **msg);

extern char s_081438dc[], s_081438e8[], s_081438f0[], s_081438fc[], s_08143908[], s_08143920[], s_0814393c[],
    s_08143948[];

int BuildAndSendSimpleResp(void *cdispatcher, int status, struct GCFStruct *msg)
{
    struct GCFStruct *gcf = 0;
    void *to = 0;
    void *from = 0;
    void *out = 0;
    void *fv = 0;
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 0;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08143948);
        ret = 0;
    } else if (GCFStruct_Init(&gcf) != 0) {
        ret = 0;
    } else if (GCFStruct_AddGCFAddr(&to, *(void **)msg->from) != 0) {
        ret = 0;
    } else if (GCFStruct_AddGCFAddr(&from, *(void **)msg->to) != 0) {
        ret = 0;
    } else {
        gcf->id = msg->id;
        gcf->type = 2;
        gcf->to = to;
        gcf->from = from;
    }
    if (ret == 1) {
        if (GCFStruct_InitFV(&fv, s_081438dc) != 0) {
            ret = 0;
            GCFStruct_FreeFV(fv);
        } else {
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
            case 3:
                if (GCFStruct_SetFV_Value(fv, 1, s_081438fc) != 0) {
                    GCFStruct_FreeFV(fv);
                    ret = 0;
                }
                break;
            case 0:
                GCFStruct_FreeFV(fv);
                ret = 0;
                break;
            }
            if (ret == 1) {
                if (GCFStruct_AppendFV(gcf, fv) != 0) {
                    GCFStruct_FreeFV(fv);
                    ret = 0;
                }
            }
        }
        if (ret == 1) {
            if (GCFCreator_Create(gcf, &out) != 0)
                ret = 0;
            else
                ret = CDispatcher_SendMsg2Router(cdispatcher, out) == 0;
        }
    }
    if (gcf != 0) {
        if (GCFStruct_FreeGCFStruct(gcf) != 0)
            ret = 0;
    }
    if (out != 0)
        internStarRec_PAL_free(out);
    return ret;
}
