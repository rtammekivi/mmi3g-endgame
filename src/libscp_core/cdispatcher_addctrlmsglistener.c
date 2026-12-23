#include "scp.h"

typedef struct CtrlListener {
    void *owner;
    void *cb;
    void *arg;
    struct CtrlListener *next;
} CtrlListener;

typedef struct CtrlEntry {
    int a0[8];
    CtrlListener *listeners;
} CtrlEntry;

typedef struct CtrlDispatcher {
    void *chan;
} CtrlDispatcher;

int CDChannel_SendError2Router(void *chan, const char *text);
int sHashList4_Find(CtrlDispatcher *d, const char *name, CtrlEntry **out) __asm__("FUN_0001222c");
int CDispatcher_AddCtrlMsgListener(CtrlDispatcher *d, const char *name, void *owner, void *cb, void *arg);

int CDispatcher_AddCtrlMsgListener(CtrlDispatcher *d, const char *name, void *owner, void *cb, void *arg)
{
    CtrlEntry *entry = NULL;
    CtrlListener *l;

    if (d == NULL || name == NULL || cb == NULL || arg == NULL) {
        return 2;
    }
    if (sHashList4_Find(d, name, &entry) != 0) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_AddCtrlMsgListener(): sCDispatcher_GetSvcEntry() failed.");
        return 4;
    }
    if (entry != NULL) {
        l = internStarRec_PAL_calloc(1, 16);
        if (l == NULL) {
            CDChannel_SendError2Router(d->chan, "CDispatcher_AddCtrlMsgListener(): StarRec_PAL_calloc() failed.");
            return 5;
        }
    } else {
        CDChannel_SendError2Router(d->chan, "CDispatcher_AddCtrlMsgListener(): service not registered.");
        return 4;
    }
    l->owner = owner;
    l->cb = cb;
    l->next = entry->listeners;
    l->arg = arg;
    entry->listeners = l;
    return 0;
}
