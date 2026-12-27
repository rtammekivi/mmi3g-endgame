/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08157220[], s_08157250[], s_08157288[], s_081572cc[], s_08157318[], s_0815732c[], s_08157334[],
    s_0815733c[], s_08157340[], s_0815737c[], s_08157384[], s_08157388[], s_08157394[], s_081573a8[], s_081573bc[],
    s_081573c4[], s_08157404[];

static inline int SAIP_CreateSSEVersionList(struct Saip *saip, struct GCFListFV **list)
{
    const char *name;
    struct GCFListFV *fv;
    int count;
    int *numbers;
    const char *version;
    const char *comment;
    int ret;
    const char *c;

    ret = 1;
    fv = 0;
    count = 0;
    numbers = 0;
    version = 0;
    comment = 0;
    c = 0;
    name = 0;
    if (saip == 0) {
        ret = 5;
    } else {
        SAIP_GetName(saip, &name);
        if (GCFStruct_InitListFV(list, s_08157318) != 0) {
            GCFStruct_FreeFV(*list);
            ret = 3;
            *list = 0;
        } else if (SaipEvent_CreateParamFV(&fv, s_0815732c, s_08157334) != 1) {
            GCFStruct_FreeFV(*list);
            ret = 3;
            *list = 0;
        } else if (GCFStruct_AppendListFV(*list, fv) != 0) {
            GCFStruct_FreeFV(*list);
            ret = 3;
            *list = 0;
        } else {
            fv = 0;
            sseGetVersion(&count, &numbers, &version, &comment);
            if (StarRec_PAL_strcmp(s_0815733c, version) == 0) {
                ret = 8;
                GCFStruct_FreeFV(*list);
                SAIP_SendError(saip, s_08157340);
                *list = 0;
            } else if (SaipEvent_CreateParamFV(&fv, s_0815737c, version) != 1) {
                GCFStruct_FreeFV(*list);
                *list = 0;
            } else if (GCFStruct_AppendListFV(*list, fv) != 0) {
                GCFStruct_FreeFV(*list);
                ret = 3;
                *list = 0;
            } else {
                fv = 0;
                if (StarRec_PAL_strcmp(s_0815733c, comment) == 0)
                    c = s_08157384;
                else
                    c = comment;
                if (SaipEvent_CreateParamFV(&fv, s_08157388, c) != 1) {
                    GCFStruct_FreeFV(*list);
                    ret = 3;
                    *list = 0;
                } else if (GCFStruct_AppendListFV(*list, fv) != 0) {
                    GCFStruct_FreeFV(*list);
                    ret = 3;
                    *list = 0;
                }
            }
        }
    }
    return ret;
}

static inline int SAIP_CreateAudioInVersionList(struct GCFListFV **list)
{
    int ret = 1;
    struct GCFListFV *sub;

    *list = 0;
    sub = 0;
    if (GCFStruct_InitListFV(list, s_08157394) != 0) {
        GCFStruct_FreeFV(*list);
        ret = 3;
        *list = 0;
    } else if (GCFStruct_InitListFV(&sub, 0) != 0) {
        GCFStruct_FreeFV(*list);
        ret = 3;
        *list = 0;
    } else {
        sub->elem = 0;
        sub->type = 5;
        if (GCFStruct_AppendListFV(*list, sub) != 0) {
            GCFStruct_FreeFV(*list);
            ret = 3;
            *list = 0;
        }
    }
    return ret;
}

static inline int SAIP_SendVersionResponse(struct Saip *saip, struct GCFStruct *gcf)
{
    int ret = 1;
    struct GCFStruct *resp = 0;
    void *cdispatcher = 0;
    const char *name = 0;
    struct GCFListFV *list = 0;

    if (saip == 0) {
        ret = 0;
    } else {
        SAIP_GetName(saip, &name);
        if (gcf == 0) {
            SAIP_SendError(saip, s_08157250);
            ret = 0;
        } else if (SAIP_GetCDispatcherHandle(saip, &cdispatcher) != 1) {
            SAIP_SendError(saip, s_08157288);
            ret = 0;
        } else if (cdispatcher == 0) {
            ret = 0;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            SAIP_SendError(saip, s_081572cc);
            ret = 0;
        }
        if (ret == 1) {
            list = 0;
            if (SAIP_CreateSSEVersionList(saip, &list) == 1) {
                if (GCFStruct_AppendFV(resp, list) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(list);
                    list = 0;
                }
            } else {
                ret = 0;
                GCFStruct_FreeFV(list);
                list = 0;
            }
        }
        if (ret == 1) {
            if (SAIP_CreateAudioInVersionList(&list) == 1) {
                if (GCFStruct_AppendFV(resp, list) != 0) {
                    ret = 0;
                    GCFStruct_FreeFV(list);
                    list = 0;
                }
            } else {
                ret = 0;
                GCFStruct_FreeFV(list);
                list = 0;
            }
        }
        if (ret == 1) {
            if (GCFStruct_AppendIdentFV(resp, s_081573a8, s_081573bc) != 0) {
                SAIP_SendError(saip, s_081573c4);
                GCFStruct_FreeGCFStruct(resp);
                ret = 0;
            }
        }
        if (ret == 1) {
            if (CDispatcher_SendGCFStruct2Router(cdispatcher, resp) != 0) {
                SAIP_SendError(saip, s_08157404);
                GCFStruct_FreeGCFStruct(resp);
                ret = 0;
            }
        }
    }
    return ret;
}

int SAIP_GetVersionCB(struct Saip *saip, struct GCFStruct *gcf) __asm__("FUN_08093890");

int SAIP_GetVersionCB(struct Saip *saip, struct GCFStruct *gcf)
{
    int ret = 0;
    const char *name = 0;

    if (saip == 0 || gcf == 0) {
        ret = 1;
    } else if (gcf->type != 1) {
        SAIP_SendError(saip, s_08157220);
        ret = 1;
    } else {
        SAIP_GetName(saip, &name);
        SAIP_SendVersionResponse(saip, gcf);
    }
    return ret;
}
