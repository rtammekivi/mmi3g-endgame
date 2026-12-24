#include "scp.h"

typedef struct EventElem {
    int type;
    int op;
    char *addr;
    char *dest;
} EventElem;

typedef struct MonitorCfg {
    char pad[64];
    int active;
} MonitorCfg;

typedef struct MonitorSvc {
    void *disp;
    char pad[108];
    MonitorCfg *cfg;
    char pad2[28];
    void *events;
    StarRec_PAL_Mutex eventMutex;
    int eventCount;
} MonitorSvc;

typedef enum EventMode { EVENT_MODE_NONE, EVENT_MODE_SET, EVENT_MODE_RESET, EVENT_MODE_RESET_ALL } EventMode;

extern const char monitorOk[] __attribute__((visibility("hidden")));
extern const char monitorError[] __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetIdentifier(void *gcf, const char *name, const char **out);
int GCFStruct_GetString(void *gcf, const char *name, const char **out);
int StarRec_PAL_strcmp(const char *a, const char *b);
char *StarRec_PAL_strcpy(char *dst, const char *src);
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int StarRec_LL_isEmpty(void *list, int *empty);
int StarRec_LL_getFirst(void *list, EventElem **e);
int StarRec_LL_getNext(void *list, EventElem **e);
int StarRec_LL_addFirst(void *list, EventElem *e);
int StarRec_LL_remove(void *list, EventElem *e);
int sMonitorSvc_DrainList(MonitorSvc *s) __asm__("FUN_00019a40");
int monitorSvcSendFVResp(MonitorSvc *s, void *msg, const char *ident, const char *value, const char *strIdent,
                         const char *strValue) __asm__("FUN_0001afb0");
int monitorSetMsgEventCb(MonitorSvc *s, int *msg) __asm__("FUN_0001b108");

static const char invalidMessage[] __attribute__((aligned(4))) = "monitorSetMsgEventCb(): invalid message.";
static const char invalidMessageType[] __attribute__((aligned(4))) = "monitorSetMsgEventCb(): invalid message type.";
static const char modeKey[] __attribute__((aligned(4))) = "mode";
static const char getModeFailed[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): GCFStruct_GetIdentifier(mode) failed.";
static const char msgTypeKey[] __attribute__((aligned(4))) = "msg_type";
static const char getMsgTypeFailed[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): GCFStruct_GetIdentifier(msg_type) failed.";
static const char msgAddrKey[] __attribute__((aligned(4))) = "msg_addr";
static const char getMsgAddrFailed[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): GCFStruct_GetIdentifier(msg_addr) failed.";
static const char destAddrKey[] __attribute__((aligned(4))) = "evnt_dest_addr";
static const char getDestAddrFailed[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): GCFStruct_GetIdentifier(evnt_dest_addr) failed.";
static const char invalidMutex[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid parameter pHandle->pLLMsgEvntAccessMutex.";
const char monitorInvalidValue[] __asm__("d_00045ba0")
    __attribute__((visibility("hidden"), aligned(4))) = "MONITOR_INVALID_VALUE";
static const char invalidList[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid parameter pHandle->pLLMsgEvnt.";
static const char invalidMode[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid parameter pEventMode.";
static const char invalidMsgType[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid parameter pGCFMsgType.";
static const char invalidMsgAddr[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid parameter pGCFMsgAddr.";
static const char invalidDestAddr[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid parameter pEventDestAddr.";
static const char modeSet[] __attribute__((aligned(4))) = "MONITOR_MODE_SET";
static const char modeReset[] __attribute__((aligned(4))) = "MONITOR_MODE_RESET";
static const char modeResetAll[] __attribute__((aligned(4))) = "MONITOR_MODE_RESET_ALL";
static const char unknownMode[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid monitor event mode passed.";
static const char msgCall[] __attribute__((aligned(4))) = "MONITOR_MSG_CALL";
static const char msgResp[] __attribute__((aligned(4))) = "MONITOR_MSG_RESP";
static const char msgEvnt[] __attribute__((aligned(4))) = "MONITOR_MSG_EVNT";
static const char msgAbrt[] __attribute__((aligned(4))) = "MONITOR_MSG_ABRT";
static const char msgCnfg[] __attribute__((aligned(4))) = "MONITOR_MSG_CNFG";
static const char msgInfo[] __attribute__((aligned(4))) = "MONITOR_MSG_INFO";
static const char msgErro[] __attribute__((aligned(4))) = "MONITOR_MSG_ERRO";
static const char msgRegs[] __attribute__((aligned(4))) = "MONITOR_MSG_REGS";
static const char msgRegc[] __attribute__((aligned(4))) = "MONITOR_MSG_REGC";
static const char msgRegf[] __attribute__((aligned(4))) = "MONITOR_MSG_REGF";
static const char msgRset[] __attribute__((aligned(4))) = "MONITOR_MSG_RSET";
static const char msgRack[] __attribute__((aligned(4))) = "MONITOR_MSG_RACK";
static const char msgRega[] __attribute__((aligned(4))) = "MONITOR_MSG_REGA";
static const char msgUrga[] __attribute__((aligned(4))) = "MONITOR_MSG_URGA";
static const char msgUrgs[] __attribute__((aligned(4))) = "MONITOR_MSG_URGS";
static const char msgUrgc[] __attribute__((aligned(4))) = "MONITOR_MSG_URGC";
static const char msgSave[] __attribute__((aligned(4))) = "MONITOR_MSG_SAVE";
static const char msgShut[] __attribute__((aligned(4))) = "MONITOR_MSG_SHUT";
static const char msgStrt[] __attribute__((aligned(4))) = "MONITOR_MSG_STRT";
static const char msgSetc[] __attribute__((aligned(4))) = "MONITOR_MSG_SETC";
static const char unknownMsgType[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), can not get GCF message type.";
static const char emptyDestAddr[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid length of the GCF event destination address.";
static const char emptyMsgAddr[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid length of the GCF message address.";
static const char resetAllMsgAddr[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid length of the GCF control message address MONITOR_MODE_RESET_ALL.";
static const char resetAllDestAddr[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid length of the GCF event message destination address MONITOR_MODE_RESET_ALL.";
static const char notActive[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), monitoring is not activated.";
static const char resetFailed[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), can not reset all entries.";
static const char wrongMode[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcControlGCFEventMsg(), invalid monitor mode processed.";
static const char invalidResult[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): Invalid return value of monitorSvcControlGCFEventMsg().";
static const char sendRespFailed[] __attribute__((aligned(4))) =
    "monitorSetMsgEventCb(): monitorSvcSendFVResp() failed.";

static __inline__ __attribute__((always_inline)) EventMode getEventMode(const char *name)
{
    EventMode mode = EVENT_MODE_NONE;

    if (StarRec_PAL_strcmp(name, modeSet) == 0) {
        mode = EVENT_MODE_SET;
    } else if (StarRec_PAL_strcmp(name, modeReset) == 0) {
        mode = EVENT_MODE_RESET;
    } else if (StarRec_PAL_strcmp(name, modeResetAll) == 0) {
        mode = EVENT_MODE_RESET_ALL;
    }
    return mode;
}

static __inline__ __attribute__((always_inline)) int getMsgType(const char *name, int *type, int *op)
{
    int ok = 1;

    if (name == NULL) {
        ok = 0;
    } else if (StarRec_PAL_strcmp(name, msgCall) == 0) {
        *type = 1;
        *op = 0;
    } else if (StarRec_PAL_strcmp(name, msgResp) == 0) {
        *type = 2;
        *op = 0;
    } else if (StarRec_PAL_strcmp(name, msgEvnt) == 0) {
        *type = 4;
        *op = 0;
    } else if (StarRec_PAL_strcmp(name, msgAbrt) == 0) {
        *type = 3;
        *op = 0;
    } else if (StarRec_PAL_strcmp(name, msgCnfg) == 0) {
        *type = 5;
        *op = 8;
    } else if (StarRec_PAL_strcmp(name, msgInfo) == 0) {
        *type = 5;
        *op = 16;
    } else if (StarRec_PAL_strcmp(name, msgErro) == 0) {
        *type = 5;
        *op = 15;
    } else if (StarRec_PAL_strcmp(name, msgRegs) == 0) {
        *type = 5;
        *op = 1;
    } else if (StarRec_PAL_strcmp(name, msgRegc) == 0) {
        *type = 5;
        *op = 3;
    } else if (StarRec_PAL_strcmp(name, msgRegf) == 0) {
        *type = 5;
        *op = 7;
    } else if (StarRec_PAL_strcmp(name, msgRset) == 0) {
        *type = 5;
        *op = 12;
    } else if (StarRec_PAL_strcmp(name, msgRack) == 0) {
        *type = 5;
        *op = 13;
    } else if (StarRec_PAL_strcmp(name, msgRega) == 0) {
        *type = 5;
        *op = 5;
    } else if (StarRec_PAL_strcmp(name, msgUrga) == 0) {
        *type = 5;
        *op = 6;
    } else if (StarRec_PAL_strcmp(name, msgUrgs) == 0) {
        *type = 5;
        *op = 2;
    } else if (StarRec_PAL_strcmp(name, msgUrgc) == 0) {
        *type = 5;
        *op = 4;
    } else if (StarRec_PAL_strcmp(name, msgSave) == 0) {
        *type = 5;
        *op = 9;
    } else if (StarRec_PAL_strcmp(name, msgShut) == 0) {
        *type = 5;
        *op = 10;
    } else if (StarRec_PAL_strcmp(name, msgStrt) == 0) {
        *type = 5;
        *op = 11;
    } else if (StarRec_PAL_strcmp(name, msgSetc) == 0) {
        *type = 5;
        *op = 14;
    } else {
        ok = 0;
    }
    return ok;
}

static __inline__ __attribute__((always_inline)) int resetEvent(MonitorSvc *s, int type, int op, const char *addr,
                                                                const char *dest)
{
    int ok = 1;
    int empty;
    EventElem *e = NULL;
    int rc;

    empty = 0;
    if (s == NULL) {
        ok = 0;
    } else if (s->eventMutex == NULL) {
        ok = 0;
    } else if (s->events == NULL) {
        ok = 0;
    } else if (addr == NULL) {
        ok = 0;
    } else if (dest == NULL) {
        ok = 0;
    } else if (StarRec_PAL_MutexWait(s->eventMutex) != 0) {
        ok = 0;
    } else {
        if (StarRec_LL_isEmpty(s->events, &empty) != 0) {
            ok = 0;
        } else if (empty == 0) {
            if (StarRec_LL_getFirst(s->events, &e) != 0) {
                ok = 0;
            } else {
                while (e != NULL) {
                    if (type == e->type && op == e->op && StarRec_PAL_strcmp(dest, e->dest) == 0 &&
                        StarRec_PAL_strcmp(addr, e->addr) == 0) {
                        if (StarRec_LL_remove(s->events, e) != 0) {
                            ok = 0;
                        } else if (e != NULL) {
                            if (e->dest != NULL) {
                                internStarRec_PAL_free(e->dest);
                                e->dest = NULL;
                            }
                            if (e->addr != NULL) {
                                internStarRec_PAL_free(e->addr);
                                e->addr = NULL;
                            }
                            internStarRec_PAL_free(e);
                            e = NULL;
                        }
                    }
                    e = NULL;
                    if (ok != 0) {
                        rc = StarRec_LL_getNext(s->events, &e);
                        if (rc != 0 && rc != 3) {
                            ok = 0;
                            e = NULL;
                        }
                    }
                }
            }
            if (ok != 0 && StarRec_LL_isEmpty(s->events, &empty) != 0) {
                ok = 0;
            }
        }
        if (empty == 1) {
            s->eventCount = 0;
        }
        StarRec_PAL_MutexSignal(s->eventMutex);
    }
    return ok;
}

static __inline__ __attribute__((always_inline)) int setEvent(MonitorSvc *s, int type, int op, const char *addr,
                                                              const char *dest)
{
    int empty;
    EventElem *e = NULL;
    int found;
    EventElem *n = NULL;
    int ok = 1;
    int rc;

    empty = 0;
    found = 0;
    if (s == NULL) {
        ok = 0;
    } else if (s->eventMutex == NULL) {
        ok = 0;
    } else if (s->events == NULL) {
        ok = 0;
    } else if (s->cfg == NULL) {
        ok = 0;
    } else if (addr == NULL) {
        ok = 0;
    } else if (dest == NULL) {
        ok = 0;
    } else if (s->cfg->active == 0) {
        ok = 0;
    } else if ((n = internStarRec_PAL_calloc(1, sizeof(*n))) == NULL) {
        ok = 0;
    } else {
        n->type = type;
        n->op = op;
        n->addr = NULL;
        n->dest = NULL;
        if ((n->addr = internStarRec_PAL_calloc(StarRec_PAL_strlen(addr) + 1, 1)) == NULL ||
            StarRec_PAL_strcpy(n->addr, addr) == NULL) {
            ok = 0;
        } else if ((n->dest = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1)) == NULL ||
                   StarRec_PAL_strcpy(n->dest, dest) == NULL) {
            ok = 0;
        } else if (StarRec_PAL_MutexWait(s->eventMutex) != 0) {
            ok = 0;
        } else {
            if (StarRec_LL_isEmpty(s->events, &empty) != 0) {
                ok = 0;
            } else if (empty == 0) {
                if (StarRec_LL_getFirst(s->events, &e) != 0) {
                    ok = 0;
                } else {
                    while (e != NULL) {
                        if (n->type == e->type && n->op == e->op && StarRec_PAL_strcmp(e->dest, n->dest) == 0 &&
                            StarRec_PAL_strcmp(e->addr, n->addr) == 0) {
                            found = 1;
                        }
                        e = NULL;
                        if (found == 0) {
                            rc = StarRec_LL_getNext(s->events, &e);
                            if (rc != 0 && rc != 3) {
                                ok = 0;
                                e = NULL;
                            }
                        }
                    }
                }
            }
            if (ok != 0 && found == 0) {
                if (StarRec_LL_addFirst(s->events, n) != 0) {
                    ok = 0;
                } else {
                    s->eventCount = 1;
                    n = NULL;
                }
            }
            StarRec_PAL_MutexSignal(s->eventMutex);
        }
        if (n != NULL) {
            if (n->dest != NULL) {
                internStarRec_PAL_free(n->dest);
                n->dest = NULL;
            }
            if (n->addr != NULL) {
                internStarRec_PAL_free(n->addr);
                n->addr = NULL;
            }
            internStarRec_PAL_free(n);
        }
    }
    return ok;
}

static __inline__ __attribute__((always_inline)) const char *
monitorSvcControlGCFEventMsg(MonitorSvc *s, const char *eventMode, const char *msgType, const char *addr,
                             const char *dest)
{
    const char *status = monitorOk;
    EventMode mode;
    int type = 0;
    int op = 0;

    if (s->disp == NULL) {
        status = monitorInvalidValue;
    } else if (s->eventMutex == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMutex);
        status = monitorInvalidValue;
    } else if (s->events == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidList);
        status = monitorInvalidValue;
    } else if (eventMode == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMode);
        status = monitorInvalidValue;
    } else if (msgType == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMsgType);
        status = monitorInvalidValue;
    } else if (addr == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidMsgAddr);
        status = monitorInvalidValue;
    } else if (dest == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidDestAddr);
        status = monitorInvalidValue;
    } else {
        mode = getEventMode(eventMode);
        if (mode == EVENT_MODE_NONE) {
            CDispatcher_SendError2Router(s->disp, unknownMode);
            status = monitorInvalidValue;
        } else if (mode != EVENT_MODE_RESET_ALL) {
            if (getMsgType(msgType, &type, &op) == 0) {
                CDispatcher_SendError2Router(s->disp, unknownMsgType);
                status = monitorInvalidValue;
            } else if (StarRec_PAL_strlen(dest) == 0) {
                CDispatcher_SendError2Router(s->disp, emptyDestAddr);
                status = monitorInvalidValue;
            } else if (type != 5 && StarRec_PAL_strlen(addr) == 0) {
                CDispatcher_SendError2Router(s->disp, emptyMsgAddr);
                status = monitorInvalidValue;
            }
        } else if (StarRec_PAL_strlen(addr) != 0) {
            CDispatcher_SendError2Router(s->disp, resetAllMsgAddr);
            status = monitorInvalidValue;
        } else if (StarRec_PAL_strlen(dest) != 0) {
            CDispatcher_SendError2Router(s->disp, resetAllDestAddr);
            status = monitorInvalidValue;
        }
        if (StarRec_PAL_strcmp(status, monitorOk) == 0) {
            if (s->cfg->active == 0) {
                CDispatcher_SendError2Router(s->disp, notActive);
                status = monitorError;
            } else {
                switch (mode) {
                case EVENT_MODE_RESET_ALL:
                    if (sMonitorSvc_DrainList(s) == 0) {
                        CDispatcher_SendError2Router(s->disp, resetFailed);
                        status = monitorError;
                    }
                    break;
                case EVENT_MODE_RESET:
                    if (resetEvent(s, type, op, addr, dest) == 0) {
                        CDispatcher_SendError2Router(s->disp, resetFailed);
                        status = monitorError;
                    }
                    break;
                case EVENT_MODE_SET:
                    if (setEvent(s, type, op, addr, dest) == 0) {
                        CDispatcher_SendError2Router(s->disp, resetFailed);
                        status = monitorError;
                    }
                    break;
                default:
                    CDispatcher_SendError2Router(s->disp, wrongMode);
                    status = monitorError;
                    break;
                }
            }
        }
    }
    return status;
}

int monitorSetMsgEventCb(MonitorSvc *s, int *msg)
{
    int ret = 0;
    const char *status = monitorOk;
    const char *mode = NULL;
    const char *msgType = NULL;
    const char *msgAddr = NULL;
    const char *destAddr = NULL;

    if (s == NULL) {
        ret = 1;
    } else {
        MonitorSvc *svc = s;
        if (msg == NULL) {
            CDispatcher_SendError2Router(svc->disp, invalidMessage);
            ret = 1;
        } else if (*msg != 1) {
            CDispatcher_SendError2Router(svc->disp, invalidMessageType);
            ret = 1;
        } else if (GCFStruct_GetIdentifier(msg, modeKey, &mode) != 0) {
            CDispatcher_SendError2Router(svc->disp, getModeFailed);
            status = monitorError;
        } else if (GCFStruct_GetIdentifier(msg, msgTypeKey, &msgType) != 0) {
            CDispatcher_SendError2Router(svc->disp, getMsgTypeFailed);
            status = monitorError;
        } else if (GCFStruct_GetString(msg, msgAddrKey, &msgAddr) != 0) {
            CDispatcher_SendError2Router(svc->disp, getMsgAddrFailed);
            status = monitorError;
        } else if (GCFStruct_GetString(msg, destAddrKey, &destAddr) != 0) {
            CDispatcher_SendError2Router(svc->disp, getDestAddrFailed);
            status = monitorError;
        } else {
            status = monitorSvcControlGCFEventMsg(svc, mode, msgType, msgAddr, destAddr);
            if (status == NULL) {
                CDispatcher_SendError2Router(svc->disp, invalidResult);
                ret = 1;
            }
        }
        if (ret == 0 && monitorSvcSendFVResp(svc, msg, monitorErrorKey, status, NULL, NULL) != 0) {
            CDispatcher_SendError2Router(svc->disp, sendRespFailed);
            ret = 1;
        }
    }
    return ret;
}
