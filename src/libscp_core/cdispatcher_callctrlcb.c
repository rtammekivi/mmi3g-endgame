#include "scp.h"

typedef struct CtrlCb {
    int type;
    int (*fn)(void *arg, void *msg);
    void *arg;
    struct CtrlCb *next;
} CtrlCb;

typedef struct CtrlSvc {
    int a[8];
    CtrlCb *cbs;
    struct CtrlSvc *next;
} CtrlSvc;

typedef struct CtrlDisp {
    void *chan;
    int a[3];
    CtrlSvc *svcs;
} CtrlDisp;

typedef struct CtrlMsg {
    int a;
    int type;
} CtrlMsg;

int CDChannel_SendError2Router(void *chan, const char *text);
int sCDispatcher_CallCtrlCb(CtrlDisp *d, CtrlSvc *svc, CtrlMsg *msg) __asm__("FUN_00013914");

int sCDispatcher_CallCtrlCb(CtrlDisp *d, CtrlSvc *svc, CtrlMsg *msg)
{
    CtrlCb *cb;
    CtrlSvc *s;

    if (d == NULL || msg == NULL) {
        return 2;
    }
    if (svc != NULL) {
        for (cb = svc->cbs; cb != NULL; cb = cb->next) {
            if (cb->type == msg->type) {
                if (cb->fn(cb->arg, msg) != 0) {
                    CDChannel_SendError2Router(d->chan, "sCDispatcher_CallCtrlCb(): callback failed.");
                    return 4;
                }
            }
        }
    } else {
        for (s = d->svcs; s != NULL; s = s->next) {
            for (cb = s->cbs; cb != NULL; cb = cb->next) {
                if (cb->type == msg->type) {
                    if (cb->fn(cb->arg, msg) != 0) {
                        CDChannel_SendError2Router(d->chan, "sCDispatcher_CallCtrlCb(): callback failed.");
                        return 4;
                    }
                }
            }
        }
    }
    return 0;
}
