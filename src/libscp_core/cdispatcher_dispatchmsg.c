#include "scp.h"

typedef struct DmText {
    const char *text;
} DmText;

typedef struct DmAddr {
    const char *name;
    DmText *sub;
} DmAddr;

typedef struct DmMsg {
    unsigned int type;
    int ctrl;
    int a8;
    DmAddr *src;
    DmAddr *dest;
    const char *name;
} DmMsg;

typedef struct DmNotify {
    int a0;
    int (*fn)(void *arg, DmMsg *msg);
    void *arg;
    struct DmNotify *next;
} DmNotify;

typedef struct DmListener {
    unsigned int hash;
    const char *name;
    void *callbacks;
    DmNotify *notifications;
    struct DmListener *next;
} DmListener;

typedef struct DmSvc {
    int a0;
    const char *name;
    DmMsg *msg;
    int a12;
    DmListener *calls;
    DmListener *responses;
    DmListener *aborts;
    DmListener *events;
    void *ctrlCbs;
    struct DmSvc *next;
} DmSvc;

typedef struct DmCfg {
    int a0;
    const char *name;
} DmCfg;

typedef struct DmDisp {
    void *chan;
    void *config;
    DmCfg *cfg;
    void *parser;
    DmSvc *svcs;
} DmDisp;

int CDChannel_SendError2Router(void *chan, const char *text);
int GCFCreator_Create(DmMsg *msg, char **text);
int GCFCreator_FreeGCFMsg(char *text);
int GCFParse_Parse(void *parser, const char *text, DmMsg **msg);
int GCFParse_FreeGCFStruct(void *parser, DmMsg *msg);
int strtoi(const char *s, unsigned int len, int *value);
unsigned int sCDispatcher_Hash(const char *name) __asm__("FUN_000121fc");
int sCDispatcher_GetSvc(DmDisp *d, const char *name, DmSvc **svc) __asm__("FUN_0001222c");
int sCDispatcher_FindCb(DmDisp *d, void *callbacks, int num, DmNotify **cb) __asm__("FUN_00012630");
int sCDispatcher_SendCtrlRack(DmDisp *d, const char *name) __asm__("FUN_00013810");
int sCDispatcher_CallCtrlCb(DmDisp *d, DmSvc *svc, DmMsg *msg) __asm__("FUN_00013914");
int CDispatcher_DispatchMsg(DmDisp *d, DmMsg *msg);

static const char invalidSubAddress[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedStdMsg(): invalid sub-address.";
static const char invalidMessageType[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedStdMsg(): invalid message type.";
static const char noCallback[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedStdMsg(): no callback is notified for this standard message.";
static const char serviceCallFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedStdMsg(): calling service call failed.";
static const char notificationFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedStdMsg(): calling notification callback function failed.";
static const char receivedStdMsgFailed[] __attribute__((aligned(4))) =
    "CDispatcher_DispatchMsg(): sCDispatcher_ReceivedStdMsg() failed.";
static const char createFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedCtrlMsg(): GCFCreator_Create() failed.";
static const char parseFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedCtrlMsg(): GCFParse_Parse() failed.";
static const char freeMsgFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedCtrlMsg(): GCFCreator_FreeGCFMsg() failed.";
static const char freeStructFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedCtrlMsg(): GCFParse_FreeGCFStruct() failed.";
static const char ctrlCallbackFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedCtrlMsg(): CDispatcher_CallCtrlCallback() failed.";
static const char allServices[] __attribute__((aligned(4))) = "*";
static const char callCtrlCbFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedCtrlMsg(): sCDispatcher_CallCtrlCb() failed.";
static const char sendCtrlRackFailed[] __attribute__((aligned(4))) =
    "sCDispatcher_ReceivedCtrlMsg(): sCDispatcher_SendCtrlRack() failed.";
static const char receivedCtrlMsgFailed[] __attribute__((aligned(4))) =
    "CDispatcher_DispatchMsg(): sCDispatcher_ReceivedCtrlMsg() failed.";
static const char invalidGcfMessage[] __attribute__((aligned(4))) =
    "CDispatcher_DispatchMsg(): invalid GCF message received.";

static __inline__ int sCDispatcher_ReceivedStdMsg(DmDisp *d, DmMsg *msg)
{
    const char *name;
    const char *srcName = NULL;
    unsigned int hash;
    unsigned int srcHash = 0;
    int match = 0;
    int stop = 0;
    int called = 0;
    DmNotify *cb = NULL;
    int num;
    int srcNum;
    DmListener *listener;
    DmNotify *notify;
    DmSvc *svc;
    const char *text;
    register DmText *sub __asm__("r0");

    num = 1;
    srcNum = 1;
    name = msg->dest->name;
    sub = msg->dest->sub;
    if (sub != NULL) {
        text = sub->text;
        if (text == NULL) {
            num = 1;
        } else {
            if (*text != '_') {
                CDChannel_SendError2Router(d->chan, invalidSubAddress);
                return 2;
            }
            text++;
            if (strtoi(text, StarRec_PAL_strlen(text), &num) == 0) {
                return 2;
            }
        }
    }
    hash = sCDispatcher_Hash(name);
    if (msg->type == 2) {
        srcName = msg->src->name;
        sub = msg->src->sub;
        if (sub != NULL) {
            text = sub->text;
            if (text == NULL) {
                srcNum = 1;
            } else {
                if (*text != '_') {
                    CDChannel_SendError2Router(d->chan, invalidSubAddress);
                    return 2;
                }
                text++;
                if (strtoi(text, StarRec_PAL_strlen(text), &srcNum) == 0) {
                    return 2;
                }
            }
        }
        srcHash = sCDispatcher_Hash(srcName);
    }
    for (svc = d->svcs; svc != NULL; svc = svc->next) {
        switch (msg->type) {
        case 1:
            listener = svc->calls;
            break;
        case 2:
            listener = svc->responses;
            break;
        case 3:
            listener = svc->aborts;
            break;
        case 4:
            listener = svc->events;
            break;
        default:
            CDChannel_SendError2Router(d->chan, invalidMessageType);
            return 2;
        }
        while (listener != NULL && stop == 0) {
            if (hash == listener->hash) {
                if (StarRec_PAL_strcmp(name, listener->name) == 0) {
                    if (sCDispatcher_FindCb(d, listener->callbacks, num, &cb) == 0) {
                        match = 1;
                    }
                }
            } else if (msg->type == 2) {
                if (srcHash == listener->hash) {
                    if (StarRec_PAL_strcmp(srcName, listener->name) == 0) {
                        if (sCDispatcher_FindCb(d, listener->callbacks, srcNum, &cb) == 0) {
                            match = 1;
                        }
                    }
                }
            }
            if (match == 1 && cb != NULL) {
                if (cb->fn(cb->arg, msg) != 0) {
                    CDChannel_SendError2Router(d->chan, serviceCallFailed);
                    return 4;
                }
                for (notify = listener->notifications; notify != NULL; notify = notify->next) {
                    if (notify->fn(notify->arg, msg) != 0) {
                        CDChannel_SendError2Router(d->chan, notificationFailed);
                        return 4;
                    }
                }
                called = 1;
                match = 0;
                stop = 1;
            }
            listener = listener->next;
        }
        stop = 0;
    }
    if (called == 0) {
        switch (msg->type) {
        case 1:
        case 2:
        case 4:
            CDChannel_SendError2Router(d->chan, noCallback);
            return 4;
        default:
            break;
        }
    }
    return 0;
}

static __inline__ int sCDispatcher_ReceivedCtrlMsg(DmDisp *d, DmMsg *msg)
{
    DmMsg *old = NULL;
    char *text = NULL;
    DmSvc *svc = NULL;

    switch (msg->ctrl) {
    case 8:
        if (sCDispatcher_GetSvc(d, msg->name, &svc) == 0 && svc != NULL) {
            old = svc->msg;
            svc->msg = NULL;
            if (GCFCreator_Create(msg, &text) != 0) {
                CDChannel_SendError2Router(d->chan, createFailed);
                return 4;
            }
            if (GCFParse_Parse(d->parser, text, &svc->msg) != 0) {
                CDChannel_SendError2Router(d->chan, parseFailed);
                return 4;
            }
            if (GCFCreator_FreeGCFMsg(text) != 0) {
                CDChannel_SendError2Router(d->chan, freeMsgFailed);
                return 4;
            }
            if (GCFParse_FreeGCFStruct(d->parser, old) != 0) {
                CDChannel_SendError2Router(d->chan, freeStructFailed);
                return 4;
            }
            if (sCDispatcher_CallCtrlCb(d, svc, msg) != 0) {
                CDChannel_SendError2Router(d->chan, ctrlCallbackFailed);
                return 4;
            }
        }
        break;
    case 12:
        if (StarRec_PAL_strcmp(msg->name, allServices) == 0) {
            if (sCDispatcher_CallCtrlCb(d, NULL, msg) != 0) {
                CDChannel_SendError2Router(d->chan, callCtrlCbFailed);
                return 4;
            }
            if (sCDispatcher_SendCtrlRack(d, d->cfg->name) != 0) {
                CDChannel_SendError2Router(d->chan, sendCtrlRackFailed);
                return 4;
            }
        } else if (sCDispatcher_GetSvc(d, msg->name, &svc) == 0) {
            if (sCDispatcher_CallCtrlCb(d, svc, msg) != 0) {
                CDChannel_SendError2Router(d->chan, callCtrlCbFailed);
                return 4;
            }
            if (sCDispatcher_SendCtrlRack(d, svc->name) != 0) {
                CDChannel_SendError2Router(d->chan, sendCtrlRackFailed);
                return 4;
            }
        }
        break;
    default:
        if (StarRec_PAL_strcmp(msg->name, allServices) == 0) {
            if (sCDispatcher_CallCtrlCb(d, NULL, msg) != 0) {
                CDChannel_SendError2Router(d->chan, callCtrlCbFailed);
                return 4;
            }
        } else if (sCDispatcher_GetSvc(d, msg->name, &svc) == 0) {
            if (sCDispatcher_CallCtrlCb(d, svc, msg) != 0) {
                CDChannel_SendError2Router(d->chan, callCtrlCbFailed);
                return 4;
            }
        }
        break;
    }
    return 0;
}

int CDispatcher_DispatchMsg(DmDisp *d, DmMsg *msg)
{
    if (d == NULL || msg == NULL) {
        return 2;
    }
    switch (msg->type) {
    case 1:
    case 2:
    case 3:
    case 4:
        if (sCDispatcher_ReceivedStdMsg(d, msg) != 0) {
            CDChannel_SendError2Router(d->chan, receivedStdMsgFailed);
        }
        break;
    case 5:
        if (sCDispatcher_ReceivedCtrlMsg(d, msg) != 0) {
            CDChannel_SendError2Router(d->chan, receivedCtrlMsgFailed);
        }
        break;
    default:
        CDChannel_SendError2Router(d->chan, invalidGcfMessage);
        break;
    }
    return 0;
}
