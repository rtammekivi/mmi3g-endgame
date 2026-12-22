/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_081400c0[], s_081400fc[], s_08140130[], s_08140174[], s_081401d0[], s_081401e4[], s_0814025c[],
    s_08140264[], s_08140300[], s_08140308[], s_081403a4[], s_08140428[], s_081404a0[], s_081404b4[], s_0814052c[],
    s_081405b0[], s_08140638[], s_081406b4[], s_081406c8[], s_081406d0[], s_08140748[], s_081407a0[];

static inline int sAmxSvcComp_GetVersionSendResp(void *cdispatcher, struct GCFStruct *resp)
{
    int ret = 0;
    struct GCFListFV *defList = 0;
    struct GCFListFV *needList = 0;
    struct GCFListFV *defElem = 0;
    struct GCFListFV *needElem = 0;

    if (cdispatcher == 0)
        ret = 1;
    else if (resp == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08140174);
        ret = 1;
    } else {
        if (GCFStruct_InitListFV(&defList, s_081401d0) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081401e4);
            ret = 1;
        } else if (GCFStruct_InitListFV(&defElem, 0) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_0814052c);
            ret = 1;
        } else if (GCFStruct_AppendStringListFV(defElem, s_0814025c) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08140264);
            ret = 1;
        } else if (GCFStruct_AppendStringListFV(defElem, s_08140300) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08140308);
            ret = 1;
        } else if (GCFStruct_AppendListFV(defList, defElem) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081403a4);
            ret = 1;
        } else if (GCFStruct_AppendFV(resp, defList) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08140428);
            ret = 1;
        } else if (GCFStruct_InitListFV(&needList, s_081404a0) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081404b4);
            ret = 1;
        } else if (GCFStruct_InitListFV(&needElem, 0) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_0814052c);
            ret = 1;
        } else if (GCFStruct_AppendListFV(needList, needElem) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081405b0);
            ret = 1;
        } else if (GCFStruct_AppendFV(resp, needList) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08140638);
            ret = 1;
        } else if (GCFStruct_AppendIdentFV(resp, s_081406b4, s_081406c8) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081406d0);
            ret = 1;
        } else if (CDispatcher_SendGCFStruct2Router(cdispatcher, resp) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08140748);
            ret = 1;
        } else
            resp = 0;
        if (ret != 0) {
            if (defElem != 0) {
                GCFStruct_FreeFV(defElem);
                defElem = 0;
            }
            if (defList != 0) {
                GCFStruct_FreeFV(defList);
                defList = 0;
            }
            if (needElem != 0) {
                GCFStruct_FreeFV(needElem);
                needElem = 0;
            }
            if (needList != 0) {
                GCFStruct_FreeFV(needList);
                needList = 0;
            }
        }
    }
    if (resp != 0)
        GCFStruct_FreeGCFStruct(resp);
    return ret;
}

int sAmxSvcComp_CbGetVersion(void *data, void *message)
{
    int ret = 0;
    struct GCFStruct *resp = 0;
    struct AmxSvcComp *comp = data;
    struct GCFStruct *msg = message;

    if (comp == 0)
        ret = 1;
    else if (msg == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081400c0);
        ret = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081400fc);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08140130);
        ret = 1;
    } else if (sAmxSvcComp_GetVersionSendResp(comp->cdispatcher, resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081407a0);
        ret = 1;
    } else
        resp = 0;
    if (ret != 0 && resp != 0) {
        GCFStruct_FreeGCFStruct(resp);
        resp = 0;
    }
    return ret;
}
