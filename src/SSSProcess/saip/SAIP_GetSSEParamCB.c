/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08156d40[], s_08156d4c[], s_08156d54[], s_08156d6c[], s_08156d80[], s_08156d9c[], s_08156db8[],
    s_08156dcc[], s_08156de0[], s_08156df0[], s_08156e00[], s_08156ec0[], s_08156f10[], s_0815733c[],
    s_08157404[], s_08157454[], s_08157484[], s_081574c4[], s_081574f4[], s_08157524[], s_08157558[],
    s_08157590[], s_081575d4[], s_08157620[];

static inline int SAIP_SendSSEDataResponse(struct Saip *saip, int result, const char *data, struct GCFStruct *gcf)
{
    int ret = 1;
    struct GCFStruct *resp = 0;
    void *cdispatcher = 0;
    const char *name = 0;

    if (saip == 0) {
        ret = 0;
    } else {
        SAIP_GetName(saip, &name);
        if (gcf == 0) {
            SAIP_SendError(saip, s_08157558);
            ret = 0;
        } else if (SAIP_GetCDispatcherHandle(saip, &cdispatcher) != 1) {
            SAIP_SendError(saip, s_08157590);
            ret = 0;
        } else if (cdispatcher == 0) {
            ret = 0;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            SAIP_SendError(saip, s_081575d4);
            ret = 0;
        } else {
            switch (result) {
#define RESP(s, value) \
    if (GCFStruct_AppendIdentFV(resp, s_08156d40, s) != 0) { \
        SAIP_SendError(saip, s_08156e00); \
        GCFStruct_FreeGCFStruct(resp); \
        ret = 0; \
    } else if (GCFStruct_AppendStringFV(resp, s_08156f10, value) != 0) { \
        SAIP_SendError(saip, s_08157620); \
        GCFStruct_FreeGCFStruct(resp); \
        ret = 0; \
    } \
    break
            case 0:
                GCFStruct_FreeGCFStruct(resp);
                ret = 0;
                break;
            case 1:
                RESP(s_08156d4c, data);
            case 2:
                RESP(s_08156d54, s_0815733c);
            case 3:
                RESP(s_08156d6c, s_0815733c);
            case 4:
                RESP(s_08156d80, s_0815733c);
            case 5:
                RESP(s_08156d9c, s_0815733c);
            case 6:
                RESP(s_08156db8, s_0815733c);
            case 7:
                RESP(s_08156dcc, s_0815733c);
            case 8:
                RESP(s_08156de0, s_0815733c);
            case 9:
                RESP(s_08156df0, s_0815733c);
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

int SAIP_GetSSEParamCB(struct Saip *saip, struct GCFStruct *gcf)
{
    int ret = 0;
    const char *id = 0;
    char *data = 0;
    const char *name = 0;
    int res;

    if (saip == 0 || gcf == 0)
        ret = 1;
    else {
        SAIP_GetName(saip, &name);
        if (gcf->type != 1) {
            SAIP_SendError(saip, s_08157454);
            ret = 1;
            res = 3;
        } else if (GCFStruct_GetString(gcf, s_08156ec0, &id) != 0) {
            SAIP_SendError(saip, s_08157484);
            res = 3;
        } else if (SAIP_WaitSAIPMutex(saip) != 1) {
            SAIP_SendError(saip, s_081574c4);
            res = 3;
        } else {
            res = SAIP_GetSSEData(saip, id, &data);
            if (res != 1)
                SAIP_SendError(saip, s_081574f4);
            if (SAIP_SignalSAIPMutex(saip) != 1) {
                SAIP_SendError(saip, s_08157524);
                res = 3;
            }
        }
        SAIP_SendSSEDataResponse(saip, res, data, gcf);
        if (data != 0) {
            internStarRec_PAL_free(data);
            data = 0;
        }
    }
    return ret;
}
