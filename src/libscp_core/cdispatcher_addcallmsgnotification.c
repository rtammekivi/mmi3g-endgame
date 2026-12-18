#include "scp.h"

typedef struct CallNotify {
    int a0;
    void *cb;
    void *arg;
    struct CallNotify *next;
} CallNotify;

typedef struct CallEntry {
    unsigned int hash;
    const char *name;
    int a8;
    CallNotify *notify;
    struct CallEntry *next;
} CallEntry;

typedef struct CallService {
    unsigned int hash;
    const char *name;
    int a8[2];
    CallEntry *lists[4];
} CallService;

int CDChannel_SendError2Router(void *chan, const char *text);
int sHashList4_Find(void **d, const char *name, CallService **out) __asm__("FUN_0001222c");
int sHashList_Find(void **d, CallEntry *list, const char *name, CallEntry **out) __asm__("FUN_00012524");

static __inline__ int sCDispatcher_AddStdNotificationCb(void **d, int type, const char *name, const char *key,
                                                         void *const cb, void *arg)
{
    CallService *svc = NULL;
    CallEntry *e = NULL;
    CallEntry *list;
    CallNotify *n;
    int ret;

    ret = sHashList4_Find(d, name, &svc);
    if (ret == 0) {
        switch (type) {
        case 1:
            list = svc->lists[0];
            break;
        case 2:
            list = svc->lists[1];
            break;
        case 3:
            list = svc->lists[2];
            break;
        case 4:
            list = svc->lists[3];
            break;
        default:
            ret = 2;
            break;
        }
        if (ret == 0) {
            ret = 4;
            if (list != NULL) {
                ret = sHashList_Find(d, list, key, &e);
                if (ret == 0) {
                    n = internStarRec_PAL_calloc(1, 16);
                    if (n == NULL) {
                        ret = 5;
                    } else {
                        n->cb = cb;
                        n->arg = arg;
                        n->next = e->notify;
                        e->notify = n;
                    }
                }
            }
        }
    }
    return ret;
}

int CDispatcher_AddCallMsgNotification(void **d, const char *name, const char *key, void *const cb, void *arg)
{
    int ret = 0;

    if (d == NULL) {
        ret = 2;
    } else if (name == NULL) {
        CDChannel_SendError2Router(*d, "CDispatcher_AddCallMsgNotification(): invalid parameter.");
        ret = 2;
    } else if (key == NULL) {
        CDChannel_SendError2Router(*d, "CDispatcher_AddCallMsgNotification(): invalid parameter.");
        ret = 2;
    } else if (cb == NULL) {
        CDChannel_SendError2Router(*d, "CDispatcher_AddCallMsgNotification(): invalid parameter.");
        ret = 2;
    } else if (arg == NULL) {
        CDChannel_SendError2Router(*d, "CDispatcher_AddCallMsgNotification(): invalid parameter.");
        ret = 2;
    } else {
        ret = sCDispatcher_AddStdNotificationCb(d, 1, name, key, cb, arg);
        if (ret != 0) {
            CDChannel_SendError2Router(
                *d, "CDispatcher_AddCallMsgNotification(): sCDispatcher_AddStdNotificationCb() failed.");
        }
    }
    return ret;
}
