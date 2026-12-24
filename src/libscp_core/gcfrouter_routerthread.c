#include "scp.h"

#define HIDDEN __attribute__((visibility("hidden")))

typedef struct RouterAddr {
    const char *name;
} RouterAddr;

typedef struct RouterMsg {
    unsigned int type;
    unsigned int ctrl;
    int a8;
    int a12;
    RouterAddr *dest;
    const char *name;
} RouterMsg;

typedef struct RouterRec {
    void *channel;
    int a4;
    char text[1];
} RouterRec;

typedef void (*RouterMonitor)(void *arg, char *msg);

extern const char gcfRouterName[] HIDDEN;

int StarRec_PAL_strcmp(const char *a, const char *b);
int MsgQueue_ReceiveMsg(MsgQueue *queue, RouterRec **rec);
int GCFParse_ParseHeader(void *parser, const char *text, RouterMsg **res);
int GCFParse_ParseParameter(void *parser, const char *text, RouterMsg *res);
int GCFParse_FreeGCFStruct(void *parser, RouterMsg *res);
int GCFStruct_GetIdentifier(RouterMsg *res, const char *name, const char **value);
int sGCFRouter_ReadLock(GCFRouterData *r);
int sGCFRouter_ReadUnlock(GCFRouterData *r);
int sRouter_SendCallback(GCFRouterIf *o, const char *text, char *msg, int c) __asm__("FUN_0000982c") HIDDEN;
int sMemMgr_Release(GCFRouterIf *o, char *data) __asm__("FUN_00009288") HIDDEN;
int sNotify_One(GCFRouterIf *o, GCFRouterNode *node, char *msg) __asm__("FUN_00009310") HIDDEN;
int sNotify_All(GCFRouterIf *o, GCFRouterNode *skip, char *msg) __asm__("FUN_00009504") HIDDEN;
int sGCFRoutingTable_AddService(void *table, const char *name, GCFRouterNode *node) __asm__("FUN_0000c0e0") HIDDEN;
int sGCFRoutingTable_FindService(void *table, const char *name, GCFRouterNode **node) __asm__("FUN_0000c1d8") HIDDEN;
int sGCFRoutingTable_RemoveService(void *table, const char *name) __asm__("FUN_0000c230") HIDDEN;
int sGCFRoutingTable_AddSvcCall(void *table, const char *call, const char *name) __asm__("FUN_0000c328") HIDDEN;
int sGCFRoutingTable_FindSvcCall(void *table, const char *name, GCFRouterNode **node) __asm__("FUN_0000c438") HIDDEN;
int sGCFRoutingTable_RemoveSvcCall(void *table, const char *call) __asm__("FUN_0000c490") HIDDEN;
int sGCFRouterCtrl_CtrlRackMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
    __asm__("FUN_000098d4") HIDDEN;
int sGCFRouterCtrl_CtrlShutMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
    __asm__("FUN_00009b08") HIDDEN;
int sGCFRoutingTable_Reset(void *table) __asm__("FUN_0000c7a4") HIDDEN;
int sGCFRouter_RouterThread(void *arg) __asm__("FUN_00009d08") HIDDEN;

int sGCFRouterCtrl_CtrlShutMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    GCFRouterData *r;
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
    } else if (r = o->data, name = res->name, r == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): invalid parameter 'pRouterData'.", msg,
                             0);
        ret = 2;
    } else if (chan != r->defChannel) {
        sRouter_SendCallback(
            o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): source channel was not default channel.", msg, 0);
        ret = 12;
    } else if (StarRec_PAL_strcmp(name, "*") == 0) {
        if (r->monitorCb != NULL) {
            ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
        }
        ret = sNotify_All(o, chan, msg);
        if (ret != 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): sGCFRouter_PostBroadcastMsg() failed.",
                                 msg, 0);
        } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
            ret = 12;
        } else {
            ret = sGCFRoutingTable_Reset(r->table);
            if (ret != 0) {
                StarRec_PAL_MutexSignal(r->listMutex);
                sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): GCFRoutingTable_Reset() failed.",
                                     msg, 0);
            } else if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            }
        }
    } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
        ret = 12;
    } else {
        ret = sGCFRoutingTable_FindService(r->table, name, &node);
        if (ret == 0) {
            ret = sGCFRoutingTable_RemoveService(r->table, name);
            if (ret != 0) {
                StarRec_PAL_MutexSignal(r->listMutex);
                sRouter_SendCallback(
                    o, "ERROR sGCFRouterCtrl_CtrlShutMsgReceived(): GCFRoutingTable_RemoveService() failed.", msg, 0);
            } else if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            } else {
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                ret = sNotify_One(o, node, msg);
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_StdMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    int stop = 0;
    GCFRouterNode *dest = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        if (r == NULL) {
            ret = 2;
        } else if (chan != NULL) {
            if (chan->a != 0 && chan != r->defChannel) {
                sRouter_SendCallback(o,
                                     "INFO sGCFRouterCtrl_StdMsgReceived(): reset in progress - message dropped",
                                     msg, 1);
                stop = 1;
            }
        } else {
            sRouter_SendCallback(
                o, "INFO sGCFRouterCtrl_StdMsgReceived(): no source channel - try to route message to destination.", msg, 1);
        }
        if (ret == 0 && r != NULL && !stop) {
            if (r->modeIn == 2 || r->modeIn == 0 || (r->modeIn == 1 && chan == r->defChannel)) {
                name = res->dest->name;
                if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                    ret = 12;
                } else {
                    ret = sGCFRoutingTable_FindSvcCall(r->table, name, &dest);
                    if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                        ret = 12;
                    } else {
                        switch (ret) {
                        case 0:
                            if (r->defChannel == dest && r->defChannel == chan) {
                                sRouter_SendCallback(
                                    o, "ERROR sGCFRouterCtrl_StdMsgReceived(): source and destination channel is the default channel.", msg, 0);
                                ret = 12;
                            }
                            break;
                        case 3:
                            ret = 0;
                            dest = r->defChannel;
                            if (chan == dest) {
                                sRouter_SendCallback(
                                    o, "ERROR sGCFRouterCtrl_StdMsgReceived(): source and destination channel is the default channel.", msg, 0);
                                ret = 12;
                            }
                            break;
                        default:
                            sRouter_SendCallback(
                                o, "ERROR sGCFRouterCtrl_StdMsgReceived(): GCFRoutingTable_FindSvcCall() failed.", msg, 0);
                            break;
                        }
                    }
                }
            } else {
                dest = r->defChannel;
            }
            if (ret == 0) {
                if (dest != NULL) {
                    if (r->monitorCb != NULL) {
                        ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                    }
                    ret = sNotify_One(o, dest, msg);
                } else {
                    sRouter_SendCallback(
                        o, "ERROR sGCFRouterCtrl_StdMsgReceived(): message dropped cause no destination channel.", msg, 0);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlRegsMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            ret = 2;
        } else if (chan == r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlRegsMsgReceived(): source pChannel is default pChannel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRegsMsgReceived(): broadcast message received.", msg, 0);
            ret = 12;
        } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
            ret = 12;
        } else {
            ret = sGCFRoutingTable_AddService(r->table, name, chan);
            if (ret != 0) {
                StarRec_PAL_MutexSignal(r->listMutex);
                sRouter_SendCallback(o,
                                     "ERROR sGCFRouterCtrl_CtrlRegsMsgReceived(): GCFRoutingTable_AddService() failed.",
                                     msg, 0);
            } else if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            } else {
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (r->defChannel != NULL) {
                    ret = sNotify_One(o, r->defChannel, msg);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlUrgsMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            ret = 2;
        } else if (chan == r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlUrgsMsgReceived(): source channel is default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(
                o, "ERROR sGCFRouterCtrl_CtrlUrgsMsgReceived(): broadcast CTRL URGS message is not allowed.", msg, 0);
            ret = 12;
        } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
            ret = 12;
        } else {
            ret = sGCFRoutingTable_RemoveService(r->table, name);
            if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            }
            if (ret == 0) {
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (r->defChannel != NULL) {
                    ret = sNotify_One(o, r->defChannel, msg);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlRegcMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    const char *id = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            ret = 2;
        } else if (chan == r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlRegcMsgReceived(): source channel is default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRegcMsgReceived(): broadcast message received.", msg, 0);
            ret = 12;
        } else if (GCFStruct_GetIdentifier(res, "CALL", &id) != 0) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlRegcMsgReceived(): GCFStruct_GetIdentifier() failed.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
            ret = 12;
        } else {
            ret = sGCFRoutingTable_AddSvcCall(r->table, id, name);
            if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            }
            if (ret == 0) {
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (r->defChannel != NULL) {
                    ret = sNotify_One(o, r->defChannel, msg);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlUrgcMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    const char *id = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlUrgcMsgReceived(): invalid phandle 'pRouterData'.", msg, 0);
            ret = 2;
        } else if (chan == r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlUrgcMsgReceived(): source channel is default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(
                o, "ERROR sGCFRouterCtrl_CtrlUrgcMsgReceived(): broadcast CTRL URGS message is not allowed.", msg, 0);
            ret = 12;
        } else if (GCFStruct_GetIdentifier(res, "CALL", &id) != 0) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlUrgcMsgReceived(): GCFStruct_GetIdentifier() failed.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
            ret = 12;
        } else {
            ret = sGCFRoutingTable_RemoveSvcCall(r->table, id);
            if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            }
            if (ret == 0) {
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (r->defChannel != NULL) {
                    ret = sNotify_One(o, r->defChannel, msg);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlRegaMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    const char *id = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            ret = 2;
        } else if (chan == r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlRegaMsgReceived(): source channel is default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRegaMsgReceived(): broadcast message received.", msg, 0);
            ret = 12;
        } else if (GCFStruct_GetIdentifier(res, "ADDR", &id) != 0) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlRegaMsgReceived(): GCFStruct_GetIdentifier() failed.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
            ret = 12;
        } else {
            ret = sGCFRoutingTable_AddSvcCall(r->table, id, name);
            if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            }
            if (ret == 0) {
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (r->defChannel != NULL) {
                    ret = sNotify_One(o, r->defChannel, msg);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlUrgaMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    const char *id = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            ret = 2;
        } else if (chan == r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlUrgaMsgReceived(): source channel is default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(
                o, "ERROR sGCFRouterCtrl_CtrlUrgaMsgReceived(): broadcast CTRL URGS message is not allowed.", msg, 0);
            ret = 12;
        } else if (GCFStruct_GetIdentifier(res, "ADDR", &id) != 0) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlUrgaMsgReceived(): GCFStruct_GetIdentifier() failed.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
            ret = 12;
        } else {
            ret = sGCFRoutingTable_RemoveSvcCall(r->table, id);
            if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                ret = 12;
            }
            if (ret == 0) {
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (r->defChannel != NULL) {
                    ret = sNotify_One(o, r->defChannel, msg);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlRegfMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        ret = 2;
    } else if (res == NULL) {
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            ret = 2;
        } else if (chan == r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlRegfMsgReceived(): source channel is default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRegfMsgReceived(): broadcast message received.", msg, 0);
            ret = 12;
        } else {
            if (r->monitorCb != NULL) {
                ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
            }
            if (r->defChannel != NULL) {
                ret = sNotify_One(o, r->defChannel, msg);
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlCnfgMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    const char *mode = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): invalid parameter 'pGcfMsg'.", NULL, 0);
        ret = 2;
    } else if (res == NULL) {
        sRouter_SendCallback(o,
                             "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): invalid parameter 'pParserResult'.", msg, 0);
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): invalid parameter 'pRouterData'.",
                                 msg, 0);
            ret = 2;
        } else if (chan != r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): source channel was not default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): broadcast message received.", msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, gcfRouterName) == 0) {
            if (GCFStruct_GetIdentifier(res, "MODE", &mode) != 0) {
                sRouter_SendCallback(o,
                                     "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): GCFStruct_GetIdentifier() failed.",
                                     msg, 0);
                ret = 12;
            } else if (StarRec_PAL_strcmp(mode, "STANDARD") == 0) {
                if (r->modeIn != 2) {
                    r->modeIn = 0;
                }
                r->modeOut = 0;
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (sNotify_All(o, chan, msg) != 0) {
                    sRouter_SendCallback(
                        o, "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): sGCFRouter_PostBroadcastMsg() failed.", msg, 0);
                }
            } else if (StarRec_PAL_strcmp(mode, "DEBUG") == 0) {
                if (r->modeIn != 2) {
                    r->modeIn = 1;
                }
                r->modeOut = 1;
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                if (sNotify_All(o, chan, msg) != 0) {
                    sRouter_SendCallback(
                        o, "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): sGCFRouter_PostBroadcastMsg() failed.", msg, 0);
                }
            } else {
                sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlCnfgMsgReceived(): invalid mode.", msg, 0);
                ret = 12;
            }
        } else {
            if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                ret = 12;
            } else {
                ret = sGCFRoutingTable_FindService(r->table, name, &node);
                if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                    ret = 12;
                }
                if (ret == 0) {
                    if (r->monitorCb != NULL) {
                        ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                    }
                    ret = sNotify_One(o, node, msg);
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlSetcMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    const char *call = NULL;
    const char *state = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): invalid parameter 'pGcfMsg'.", NULL, 0);
        ret = 2;
    } else if (res == NULL) {
        sRouter_SendCallback(o,
                             "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): invalid parameter 'pParserResult'.", msg, 0);
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): invalid parameter 'pRouterData'.",
                                 msg, 0);
            ret = 2;
        } else if (chan != r->defChannel) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): source channel was not default channel.",
                                 msg, 0);
            ret = 12;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): broadcast message received.", msg, 0);
            ret = 12;
        } else {
            if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                ret = 12;
            } else {
                ret = sGCFRoutingTable_FindService(r->table, name, &node);
                if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                    ret = 12;
                }
                if (ret == 0) {
                    if (GCFStruct_GetIdentifier(res, "CALL", &call) != 0) {
                        sRouter_SendCallback(
                            o, "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): GCFStruct_GetIdentifier() failed.", msg, 0);
                        ret = 12;
                    } else if (GCFStruct_GetIdentifier(res, "STATE", &state) != 0) {
                        sRouter_SendCallback(
                            o, "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): GCFStruct_GetIdentifier() failed.", msg, 0);
                        ret = 12;
                    } else if (StarRec_PAL_strcmp(state, "ENABLED") == 0) {
                        if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                            ret = 12;
                        } else {
                            ret = sGCFRoutingTable_AddSvcCall(r->table, call, name);
                            if (ret != 0) {
                                StarRec_PAL_MutexSignal(r->listMutex);
                                sRouter_SendCallback(
                                    o, "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): GCFRoutingTable_AddSvcCall() failed.", msg, 0);
                            } else if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                                ret = 12;
                            }
                        }
                    } else if (StarRec_PAL_strcmp(state, "DISABLED") == 0) {
                        if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                            ret = 12;
                        } else {
                            ret = sGCFRoutingTable_RemoveSvcCall(r->table, call);
                            if (ret != 0) {
                                StarRec_PAL_MutexSignal(r->listMutex);
                                sRouter_SendCallback(
                                    o, "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): GCFRoutingTable_RemoveSvcCall() failed.", msg, 0);
                            } else if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                                ret = 12;
                            }
                        }
                    } else {
                        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlSetcMsgReceived(): invalid state.", msg, 0);
                        ret = 12;
                    }
                    if (ret == 0) {
                        if (r->monitorCb != NULL) {
                            ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                        }
                        ret = sNotify_One(o, node, msg);
                    }
                }
            }
        }
    }
    return ret;
}

static inline int sGCFRouterCtrl_CtrlRsetMsgReceived(GCFRouterIf *o, GCFRouterNode *chan, char *msg, RouterMsg *res)
{
    int ret = 0;
    GCFRouterNode *node = NULL;
    const char *mode = NULL;
    GCFRouterData *r;
    const char *name;

    if (o == NULL) {
        ret = 2;
    } else if (chan == NULL) {
        ret = 2;
    } else if (msg == NULL) {
        sRouter_SendCallback(o, "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): invalid parameter 'pGcfMsg'.", NULL, 0);
        ret = 2;
    } else if (res == NULL) {
        sRouter_SendCallback(o,
                             "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): invalid parameter 'pParserResult'.", msg, 0);
        ret = 2;
    } else {
        r = o->data;
        name = res->name;
        if (r == NULL) {
            sRouter_SendCallback(o,
                                 "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): invalid parameter 'pRouterData'.",
                                 msg, 0);
            ret = 2;
        } else if (StarRec_PAL_strcmp(name, "*") == 0) {
            ret = GCFStruct_GetIdentifier(res, "mode", &mode);
            switch (ret) {
            case 0:
                if (StarRec_PAL_strcmp(mode, "SHUTDOWN") == 0) {
                    if (r->monitorCb != NULL) {
                        ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                    }
                    for (node = r->channels; node != NULL; node = node->next) {
                        ret = sNotify_One(o, node, msg);
                        if (ret != 0) {
                            sRouter_SendCallback(o,
                                                 "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): unable to post message.",
                                                 msg, 0);
                        } else if (node != r->defChannel) {
                            node->a++;
                        }
                    }
                } else {
                    sRouter_SendCallback(
                        o, "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): invalid reset mode parameter received.", msg, 0);
                    ret = 12;
                }
                break;
            case 4:
                if (r->monitorCb != NULL) {
                    ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                }
                for (node = r->channels; node != NULL; node = node->next) {
                    if (node != r->defChannel) {
                        ret = sNotify_One(o, node, msg);
                        if (ret != 0) {
                            sRouter_SendCallback(o,
                                                 "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): unable to post message.",
                                                 msg, 0);
                        } else {
                            node->a++;
                        }
                    }
                }
                break;
            default:
                sRouter_SendCallback(o,
                                     "ERROR sGCFRouterCtrl_CtrlRsetMsgReceived(): GCFStruct_GetIdentifier() failed.",
                                     msg, 0);
                break;
            }
        } else {
            if (StarRec_PAL_MutexWait(r->listMutex) != 0) {
                ret = 12;
            } else {
                ret = sGCFRoutingTable_FindService(r->table, name, &node);
                if (StarRec_PAL_MutexSignal(r->listMutex) != 0) {
                    ret = 12;
                }
                if (ret == 0) {
                    if (r->monitorCb != NULL) {
                        ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                    }
                    ret = sNotify_One(o, node, msg);
                    if (ret == 0) {
                        node->a++;
                    }
                }
            }
        }
    }
    return ret;
}

int sGCFRouter_RouterThread(void *arg)
{
    GCFRouterIf *o = NULL;
    void *parser = NULL;
    RouterRec *rec = NULL;
    RouterMsg *res = NULL;
    GCFRouterData *r = NULL;
    GCFRouterNode *node = NULL;
    char *msg = NULL;
    int end = 0;
    int found = 0;

    o = arg;
    if (o != NULL) {
        r = o->data;
        if (r == NULL) {
            sRouter_SendCallback(o, "ERROR sGCFRouter_RouterThread(): invalid parameter 'pRouterData'.", NULL, 0);
        } else if (GCFParse_Init(&parser) != 0) {
            sRouter_SendCallback(o, "ERROR sGCFRouter_RouterThread(): GCFParse_Init() failed.", NULL, 0);
        } else {
            do {
                node = NULL;
                rec = NULL;
                msg = NULL;
                res = NULL;
                found = 0;
                if (MsgQueue_ReceiveMsg(r->queue, &rec) != 0) {
                    sRouter_SendCallback(o, "ERROR sGCFRouter_RouterThread(): MsgQueue_ReceiveMsg() failed.", NULL, 0);
                } else if (rec == NULL) {
                    end = 1;
                } else {
                    msg = rec->text;
                    if (sGCFRouter_ReadLock(r) != 0) {
                        sRouter_SendCallback(
                            o, "ERROR sGCFRouter_RouterThread(): sGCFRouter_RequestChannelListRead() failed.", NULL, 0);
                    } else {
                        node = r->channels;
                        while (node != NULL && !found) {
                            if (node->channel == rec->channel) {
                                found = 1;
                            } else {
                                node = node->next;
                            }
                        }
                        if (GCFParse_ParseHeader(parser, msg, &res) == 0) {
                            switch (res->type) {
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                                sGCFRouterCtrl_StdMsgReceived(o, node, msg, res);
                                break;
                            case 5:
                                if (GCFParse_ParseParameter(parser, msg, res) == 0) {
                                switch (res->ctrl) {
                                case 1:
                                    sGCFRouterCtrl_CtrlRegsMsgReceived(o, node, msg, res);
                                    break;
                                case 2:
                                    sGCFRouterCtrl_CtrlUrgsMsgReceived(o, node, msg, res);
                                    break;
                                case 3:
                                    sGCFRouterCtrl_CtrlRegcMsgReceived(o, node, msg, res);
                                    break;
                                case 4:
                                    sGCFRouterCtrl_CtrlUrgcMsgReceived(o, node, msg, res);
                                    break;
                                case 5:
                                    sGCFRouterCtrl_CtrlRegaMsgReceived(o, node, msg, res);
                                    break;
                                case 6:
                                    sGCFRouterCtrl_CtrlUrgaMsgReceived(o, node, msg, res);
                                    break;
                                case 7:
                                    sGCFRouterCtrl_CtrlRegfMsgReceived(o, node, msg, res);
                                    break;
                                case 8:
                                    sGCFRouterCtrl_CtrlCnfgMsgReceived(o, node, msg, res);
                                    break;
                                case 14:
                                    sGCFRouterCtrl_CtrlSetcMsgReceived(o, node, msg, res);
                                    break;
                                case 12:
                                    sGCFRouterCtrl_CtrlRsetMsgReceived(o, node, msg, res);
                                    break;
                                case 13:
                                    sGCFRouterCtrl_CtrlRackMsgReceived(o, node, msg, res);
                                    break;
                                case 10:
                                    sGCFRouterCtrl_CtrlShutMsgReceived(o, node, msg, res);
                                    break;
                                default:
                                    if (node != r->defChannel) {
                                        if (r->monitorCb != NULL) {
                                            ((RouterMonitor)r->monitorCb)(r->monitorArg, msg);
                                        }
                                        if (r->defChannel != NULL) {
                                            sNotify_One(o, r->defChannel, msg);
                                        }
                                    } else {
                                        sRouter_SendCallback(o, "CTRL message from default channel to itself", msg, 0);
                                    }
                                    break;
                                }
                                } else {
                                    sRouter_SendCallback(o, "message parsing failed", msg, 0);
                                }
                                break;
                            default:
                                sRouter_SendCallback(o, "unknown message type", msg, 0);
                                break;
                            }
                            GCFParse_FreeGCFStruct(parser, res);
                        } else {
                            sRouter_SendCallback(o, "message header parsing failed", msg, 0);
                        }
                        sMemMgr_Release(o, msg);
                        if (sGCFRouter_ReadUnlock(r) != 0) {
                            sRouter_SendCallback(
                                o, "ERROR sGCFRouter_RouterThread(): sGCFRouter_ReleaseChannelListRead() failed.", NULL, 0);
                        }
                    }
                }
            } while (!end);
        }
    }
    GCFParse_DeInit(&parser);
    return 0;
}
