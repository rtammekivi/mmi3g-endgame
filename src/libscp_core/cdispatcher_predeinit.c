#include "scp.h"

typedef struct CDPreDeInit {
    void *fn;
    void *arg;
    struct CDPreDeInit *next;
} CDPreDeInit;

typedef struct CDispatcherSvc {
    void *chan;
    char pad[16];
    CDPreDeInit *preDeInit;
} CDispatcherSvc;

int CDChannel_SendError2Router(void *chan, const char *text);

int CDispatcher_AddPreDeInitListener(CDispatcherSvc *d, void *fn, void *arg)
{
    int ret = 0;
    CDPreDeInit *l;

    if (d == NULL) {
        ret = 2;
    } else if (fn == NULL) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_AddPreDeInitListener(): invalid parameter.");
        ret = 2;
    } else if (arg == NULL) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_AddPreDeInitListener(): invalid parameter.");
        ret = 2;
    } else {
        l = internStarRec_PAL_calloc(1, 12);
        if (l == NULL) {
            CDChannel_SendError2Router(d->chan, "CDispatcher_AddPreDeInitListener(): StarRec_PAL_calloc() failed.");
            ret = 5;
        } else {
            l->fn = fn;
            l->next = d->preDeInit;
            l->arg = arg;
            d->preDeInit = l;
        }
    }
    return ret;
}
