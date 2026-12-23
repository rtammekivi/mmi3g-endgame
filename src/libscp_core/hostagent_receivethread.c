#include "scp.h"

typedef struct GCFDecollator GCFDecollator;

typedef struct HaMem {
    int (*alloc)(struct HaMem *m, int size, char **out);
    int (*free)(struct HaMem *m, void *p);
} HaMem;

typedef struct HaHandle {
    int (*open)(struct HaHandle *h);
    int (*close)(struct HaHandle *h);
    void *a8;
    int (*accept)(struct HaHandle *h);
    int (*read)(struct HaHandle *h, char *buf, int size, int *len);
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
    void *pool;
    MsgQueue *queue;
    int running;
    int stopped;
    StarRec_PAL_Sema sema;
    HaCfg *cfg;
    int optional;
    int overflow;
    int a68[5];
    int bufSize;
    unsigned int block;
    unsigned int msgSize;
} HaData;

typedef struct HostAgent {
    void *fn[4];
    HaData *data;
} HostAgent;

int GCFDecollator_Init(GCFDecollator **pd, void (*cb)(GCFDecollator *, void *), void *arg, unsigned int *block,
                       unsigned int *size);
int GCFDecollator_DeInit(GCFDecollator **pd);
unsigned int GCFDecollator_NewData(GCFDecollator *d, const unsigned char *data, unsigned int len);
int GCFDecollator_Clear(GCFDecollator *d);
int SAM_Reset(void *s);
void sHostAgent_DataReceived(GCFDecollator *dec, void *agent) __asm__("FUN_00016c98") __attribute__((visibility("hidden")));
int sHostAgent_TimeoutThread(void *arg) __asm__("FUN_00016c4c") __attribute__((visibility("hidden")));
int sHostAgent_ReceiveThread(HostAgent *agent) __asm__("FUN_000169a0") __attribute__((visibility("hidden")));

static __inline__ int sHostAgent_ResetSam(HostAgent *agent)
{
    int ret = 0;

    if (agent == NULL || agent->data == NULL || agent->data->samHandle == NULL) {
        ret = 1;
    } else if (SAM_Reset(agent->data->samHandle) != 0) {
        ret = 4;
    }
    return ret;
}

int sHostAgent_ReceiveThread(HostAgent *agent)
{
    int ret = 0;
    GCFDecollator *dec = NULL;
    int len = 0;
    char *buf;
    HaData *d;
    unsigned int t;
    int rc;
    unsigned int state;

    if (agent != NULL && (t = (unsigned int)agent->data) != 0) {
        d = (HaData *)t;
        buf = internStarRec_PAL_calloc(d->bufSize, 1);
        if (buf == NULL) {
            ret = 2;
        } else if (GCFDecollator_Init(&dec, sHostAgent_DataReceived, agent, &d->block, &d->msgSize) != 0) {
            ret = 4;
        } else if (d->handle->open(d->handle) != 0) {
            d->running = 2;
            ret = 4;
        } else {
            if (d->cfg->value->timeout >= 0) {
                if (StarRec_PAL_ThreadCreate(d->timeout, sHostAgent_TimeoutThread, d) != 0) {
                    ret = 4;
                }
            }
            if (ret == 0) {
                StarRec_PAL_printf("\tWaiting for connection.\n");
                if (d->handle->accept(d->handle) != 0) {
                    d->running = 3;
                    ret = 4;
                } else {
                    StarRec_PAL_printf("\tConnection established.\n");
                    d->running = 1;
                    if (StarRec_PAL_SemaSignal(d->sema) != 0) {
                        ret = 4;
                    }
                    while (ret == 0) {
                        rc = d->handle->read(d->handle, buf, d->bufSize, &len);
                        if (d->stopped == 1) {
                            ret = 4;
                        } else if (rc == 0 && len == 0) {
                            ret = sHostAgent_ResetSam(agent);
                            if (ret == 0) {
                                ret = 4;
                            }
                        } else {
                            state = GCFDecollator_NewData(dec, (unsigned char *)buf, len);
                            if (state > 1) {
                                if (state != 2) {
                                    ret = 4;
                                } else if (GCFDecollator_Clear(dec) != 0) {
                                    ret = 4;
                                } else if (StarRec_PAL_MutexWait(d->mutex) != 0) {
                                    ret = 4;
                                } else {
                                    d->overflow = 1;
                                    if (StarRec_PAL_MutexSignal(d->mutex) != 0) {
                                        ret = 4;
                                    } else if (GCFDecollator_NewData(dec, (unsigned char *)buf, len) > 1) {
                                        ret = 4;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (buf != NULL) {
            internStarRec_PAL_free(buf);
        }
        if (dec != NULL) {
            if (GCFDecollator_DeInit(&dec) != 0) {
                ret = 4;
            }
        }
        if (ret != 0) {
            StarRec_PAL_SemaSignal(d->sema);
        }
    }
    return 0;
}
