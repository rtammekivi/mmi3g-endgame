#include "scp.h"

typedef struct MsgQueueStatus {
    int count;
    int maxCount;
    unsigned int size;
} MsgQueueStatus;

typedef struct HaMem {
    int (*alloc)(struct HaMem *m, int size, char **out);
    int (*free)(struct HaMem *m, void *p);
} HaMem;

typedef struct HaHandle {
    void *a0;
    int (*close)(struct HaHandle *h);
} HaHandle;

typedef struct HaCfgValue {
    int a0[2];
    int timeout;
} HaCfgValue;

typedef struct HaCfg {
    void *a0;
    HaCfgValue *value;
} HaCfg;

typedef struct HaData {
    HaMem *mem;
    void *parser;
    HaHandle *handle;
    void *samHandle;
    StarRec_PAL_Thread ddsReceive;
    StarRec_PAL_Thread ddsSend;
    StarRec_PAL_Thread timeout;
    StarRec_PAL_Thread msgList;
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Mutex *pool;
    MsgQueue *queue;
    int running;
    int stopped;
    StarRec_PAL_Sema sema;
    HaCfg *cfg;
    int optional;
} HaData;

typedef struct HostAgent {
    void *fn[4];
    HaData *data;
} HostAgent;

int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);
int MsgQueue_ReceiveMsg(MsgQueue *q, void **msg);
int MsgQueue_GetStatus(MsgQueue *q, MsgQueueStatus *status);
int sLocked_Op(StarRec_PAL_Mutex *o, void **p) __asm__("FUN_00017948");
int sHostAgent_Stop(HostAgent *agent) __asm__("FUN_00016584") __attribute__((visibility("hidden")));

static __inline__ int sHostAgent_FreePool(HostAgent *agent)
{
    int ret = 0;
    void *item = NULL;
    HaData *d;
    HaData *t;

    if (agent == NULL || (t = agent->data) == NULL) {
        ret = 1;
    } else {
        d = t;
        do {
            item = NULL;
            if (sLocked_Op(d->pool, &item) != 0) {
                ret = 4;
            } else if (item != NULL) {
                if (d->mem->free(d->mem, item) != 0) {
                    ret = 4;
                }
            }
        } while (item != NULL && ret == 0);
    }
    return ret;
}

int sHostAgent_Stop(HostAgent *agent)
{
    int ret = 0;
    void *msg = NULL;
    int status;
    MsgQueueStatus st;
    HaData *d;
    HaData *t;
    int i;

    memset(&st, 0, sizeof(st));
    status = 0;
    if (agent == NULL || (t = agent->data) == NULL) {
        ret = 2;
    } else {
        d = t;
        d->stopped = 1;
        if (d->ddsSend != NULL || d->msgList != NULL) {
            if (MsgQueue_SendMsg(d->queue, NULL, 256) != 0) {
                ret = 4;
            } else {
                StarRec_PAL_ThreadWait(d->ddsSend, (int)&status);
                StarRec_PAL_ThreadWait(d->msgList, (int)&status);
            }
        }
        if (ret == 0) {
            if (d->timeout != NULL && d->cfg->value->timeout >= 0) {
                StarRec_PAL_ThreadWait(d->timeout, (int)&status);
                d->optional = 0;
            }
            if (d->ddsReceive != NULL) {
                if (d->handle != NULL) {
                    if (d->handle->close(d->handle) != 0) {
                        ret = 4;
                    }
                }
                if (ret == 0) {
                    StarRec_PAL_ThreadWait(d->ddsReceive, (int)&status);
                }
            }
            if (ret == 0) {
                if (sHostAgent_FreePool(agent) != 0) {
                    ret = 4;
                } else if (MsgQueue_GetStatus(d->queue, &st) != 0) {
                    ret = 4;
                } else if (st.count != 0) {
                    for (i = 0; i < st.count; i++) {
                        if (MsgQueue_ReceiveMsg(d->queue, &msg) != 0) {
                            ret = 4;
                        } else if (msg != NULL) {
                            if (d->mem->free(d->mem, msg) != 0) {
                                ret = 4;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
