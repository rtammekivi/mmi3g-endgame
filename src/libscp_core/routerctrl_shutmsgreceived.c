#include "scp.h"

typedef struct ShRouter {
    int a0;
    int a4;
    StarRec_PAL_Mutex mutex;
    int a12[7];
    void *source;
    void *table;
    int a48[3];
    void (*monitor)(void *arg, char *msg);
    void *monitorArg;
} ShRouter;

typedef struct ShOwner {
    int a0[6];
    ShRouter *router;
} ShOwner;

typedef struct ShParser {
    int a0[5];
    const char *name;
} ShParser;

int sRouter_SendCallback(ShOwner *o, const char *text, char *msg, int c) __asm__("FUN_0000982c");
int sNotify_All(ShOwner *o, void *skip, char *msg) __asm__("FUN_00009504");
int sNotify_One(ShOwner *o, void *node, char *msg) __asm__("FUN_00009310");
int sCfg_Lookup(void *table, const char *name, void **out) __asm__("FUN_0000c1d8");
int sHashList_RemoveByName(void *table, const char *name) __asm__("FUN_0000c230");
int sNode_Close(void *table) __asm__("FUN_0000c7a4");
int StarRec_PAL_strcmp(const char *a, const char *b);
int sGCFRouterCtrl_CtrlShutMsgReceived(ShOwner *o, void *chan, char *msg, ShParser *res) __asm__("FUN_00009b08");

int sGCFRouterCtrl_CtrlShutMsgReceived(ShOwner *o, void *chan, char *msg, ShParser *res)
{
    int ret = 0;
    void *node = NULL;
    ShRouter *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): invalid parameter 'pGcfMsg'.", NULL, 0);
        ret = 2;
    } else if (res == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): invalid parameter 'pParserResult'.", msg,
                             0);
        ret = 2;
    } else if (r = o->router, name = res->name, r == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): invalid parameter 'pRouterData'.", msg,
                             0);
        ret = 2;
    } else if (chan != r->source) {
        sRouter_SendCallback(
            o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): source channel was not default channel.", msg, 0);
        ret = 12;
    } else if (StarRec_PAL_strcmp(name, "*") == 0) {
        if (r->monitor != NULL) {
            r->monitor(r->monitorArg, msg);
        }
        ret = sNotify_All(o, chan, msg);
        if (ret != 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): sGCFRouter_PostBroadcastMsg() failed.",
                                 msg, 0);
        } else if (StarRec_PAL_MutexWait(r->mutex) != 0) {
            ret = 12;
        } else {
            ret = sNode_Close(r->table);
            if (ret != 0) {
                StarRec_PAL_MutexSignal(r->mutex);
                sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): GCFRoutingTable_Reset() failed.",
                                     msg, 0);
            } else if (StarRec_PAL_MutexSignal(r->mutex) != 0) {
                ret = 12;
            }
        }
    } else if (StarRec_PAL_MutexWait(r->mutex) != 0) {
        ret = 12;
    } else {
        ret = sCfg_Lookup(r->table, name, &node);
        if (ret == 0) {
            ret = sHashList_RemoveByName(r->table, name);
            if (ret != 0) {
                StarRec_PAL_MutexSignal(r->mutex);
                sRouter_SendCallback(
                    o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): GCFRoutingTable_RemoveService() failed.", msg, 0);
            } else if (StarRec_PAL_MutexSignal(r->mutex) != 0) {
                ret = 12;
            } else {
                if (r->monitor != NULL) {
                    r->monitor(r->monitorArg, msg);
                }
                ret = sNotify_One(o, node, msg);
            }
        }
    }
    return ret;
}
