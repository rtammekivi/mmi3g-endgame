/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

extern char s_0813f888[], s_0813f890[], s_0813f8a8[], s_0813fd88[], s_0813fdc0[], s_0813fdf4[], s_0813fe34[],
    s_0813fe40[], s_0813fe84[];

static inline int sAmxSvcComp_GetNodesCreateList(struct AmxSvcComp *comp, struct GCFListFV **list)
{
    int ret = 0;
    struct GCFListFV *nodeList = 0;
    struct GCFListFV *node = 0;
    struct AmxModeData *data = 0;
    struct AmxLink *link;

    if (*list != 0)
        ret = 1;
    else if (comp->mode != 0 && *comp->mode != 0) {
        if (sAmxSvcComp_GetModeData(comp, comp->mode, &data) != 0)
            ret = 1;
        else if (data->links != 0) {
            if (GCFStruct_InitListFV(&nodeList, s_0813fe34) != 0)
                ret = 1;
            link = data->links;
            while (link != 0 && ret == 0) {
                if (GCFStruct_InitListFV(&node, 0) != 0)
                    ret = 1;
                else if (GCFStruct_AppendStringListFV(node, link->input) != 0)
                    ret = 1;
                else if (GCFStruct_AppendStringListFV(node, link->output) != 0)
                    ret = 1;
                else if (GCFStruct_AppendListFV(nodeList, node) != 0)
                    ret = 1;
                else {
                    node = 0;
                    link = link->next;
                }
            }
            if (ret == 0) {
                *list = nodeList;
                nodeList = 0;
            } else {
                if (nodeList != 0)
                    GCFStruct_FreeFV(nodeList);
                if (node != 0)
                    GCFStruct_FreeFV(node);
            }
        }
    }
    return ret;
}

static inline int sAmxSvcComp_GetNodesSendResp(struct AmxSvcComp *comp, struct GCFStruct **resp, unsigned int error,
                                               struct GCFListFV **list)
{
    int ret = 0;
    struct GCFListFV *nodeList = 0;
    struct GCFListFV *node = 0;

    if (comp == 0)
        ret = 1;
    else if (*resp == 0)
        ret = 1;
    else if (error > 1)
        ret = 1;
    else {
        if (*list == 0 || error != 0) {
            if (GCFStruct_InitListFV(&nodeList, s_0813fe34) != 0)
                ret = 1;
            else if (GCFStruct_InitListFV(&node, 0) != 0)
                ret = 1;
            else if (GCFStruct_AppendListFV(nodeList, node) != 0)
                ret = 1;
            else {
                node = 0;
                if (GCFStruct_AppendFV(*resp, nodeList) != 0)
                    ret = 1;
                else
                    nodeList = 0;
            }
        } else {
            if (GCFStruct_AppendFV(*resp, *list) != 0)
                ret = 1;
            else
                *list = 0;
        }
        if (ret == 0) {
            if (error == 0) {
                if (GCFStruct_AppendIdentFV(*resp, s_0813f888, s_0813f890) != 0)
                    ret = 1;
            } else {
                if (GCFStruct_AppendIdentFV(*resp, s_0813f888, s_0813f8a8) != 0)
                    ret = 1;
            }
        }
        if (ret == 0) {
            if (CDispatcher_SendGCFStruct2Router(comp->cdispatcher, *resp) != 0)
                ret = 1;
            else
                *resp = 0;
        }
    }
    if (ret != 0) {
        if (nodeList != 0)
            GCFStruct_FreeFV(nodeList);
        if (node != 0)
            GCFStruct_FreeFV(node);
    }
    return ret;
}

int sAmxSvcComp_CbGetNodes(void *data, void *message)
{
    struct AmxSvcComp *comp = data;
    struct GCFStruct *msg = message;
    int ret = 0;
    unsigned int error = 0;
    struct GCFStruct *resp = 0;
    struct GCFListFV *list = 0;

    if (comp == 0)
        ret = 1;
    else if (msg == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813fd88);
        ret = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813fdc0);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0813fdf4);
        ret = 1;
    } else {
        if (sAmxSvcComp_GetNodesCreateList(comp, &list) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0813fe40);
            error = 1;
        }
        if (sAmxSvcComp_GetNodesSendResp(comp, &resp, error, &list) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0813fe84);
            ret = 1;
        }
        if (ret != 0) {
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
            if (list != 0)
                GCFStruct_FreeFV(list);
        }
    }
    return ret;
}
