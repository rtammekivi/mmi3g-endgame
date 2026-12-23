#include "scp.h"

struct SasAtConn;
struct SasAtListener;

typedef struct SasAtConn {
    void *fn0;
    int (*close)(struct SasAtConn *c);
} SasAtConn;

typedef struct SasAtListener {
    void *fn0;
    void *fn4;
    int (*accept)(struct SasAtListener *l, SasAtConn **conn, int arg);
} SasAtListener;

typedef struct SasAtInfo {
    int a0;
    void *handler;
} SasAtInfo;

typedef struct SasAtCfg {
    int a0[2];
    SasAtInfo *info;
} SasAtCfg;

typedef struct SasAtNode {
    int a0;
    struct SasAtNode *next;
    void *channel;
} SasAtNode;

typedef struct SasAtData {
    int a0;
    int running;
    SasAtNode *nodes;
    StarRec_PAL_Mutex mutex;
    int a16;
    StarRec_PAL_Sema sema;
    void *router;
    SasAtListener *listener;
    SasAtCfg *cfg;
    int a36[5];
    int stop;
    int arg;
    int ready;
} SasAtData;

typedef struct SasAtServer {
    int a0[4];
    SasAtData *data;
} SasAtServer;

typedef struct SasAtInit {
    SasAtConn *conn;
    void *handler;
    int (*add)(char *arg, void *o);
    SasAtServer *server;
} SasAtInit;

int GCFRouter_AddChannel(void *router, void *channel);
int sWaitPool_Add(char *arg, void *o) __asm__("FUN_000376f4") __attribute__((visibility("hidden")));
int sSpSvc_Open(void **channel, SasAtInit *init) __asm__("FUN_00038dc4");
int sSpSvc_Close(void **channel) __asm__("FUN_00038fec");
void *sSpeechApiServer_AcceptThread(SasAtServer *s) __asm__("FUN_00037980");

void *sSpeechApiServer_AcceptThread(SasAtServer *s)
{
    void *ret = NULL;
    SasAtConn *conn = NULL;
    SasAtData *d;
    SasAtNode *node;
    SasAtInit init;
    int rc;

    if (s == NULL) {
        return NULL;
    }
    if ((d = s->data) == NULL || d->sema == NULL) {
        return NULL;
    }
    if (d->running == 0 && StarRec_PAL_SemaWait(d->sema) != 0) {
        return NULL;
    }
    if (d->listener == NULL) {
        return ret;
    }
    while (d->stop != 1) {
        if (d->running == 0 || d->ready == 0) {
            if (StarRec_PAL_SemaWait(d->sema) != 0) {
                return ret;
            }
        } else if (d->running == 1) {
            rc = d->listener->accept(d->listener, &conn, d->arg);
            if (rc != 0) {
                if (rc != 1) {
                    return ret;
                }
                d->running = 0;
            }
            if (conn != NULL) {
                node = internStarRec_PAL_calloc(1, 12);
                rc = 0;
                if (d->router == NULL) {
                    return ret;
                }
                node->a0 = rc;
                init.conn = conn;
                init.server = s;
                init.handler = d->cfg->info->handler;
                init.add = sWaitPool_Add;
                if (sSpSvc_Open(&node->channel, &init) != 0) {
                    init.conn->close(init.conn);
                    internStarRec_PAL_free(node);
                } else if (StarRec_PAL_MutexWait(d->mutex) != 0) {
                    internStarRec_PAL_free(node);
                } else {
                    node->next = d->nodes;
                    d->nodes = node;
                    if (StarRec_PAL_MutexSignal(d->mutex) != 0) {
                        internStarRec_PAL_free(node);
                    } else if (GCFRouter_AddChannel(d->router, node->channel) != 0) {
                        if (StarRec_PAL_MutexWait(d->mutex) == 0) {
                            d->nodes = node->next;
                            StarRec_PAL_MutexSignal(d->mutex);
                            sSpSvc_Close(&node->channel);
                            internStarRec_PAL_free(node);
                        }
                    }
                }
                conn = NULL;
            }
        }
    }
    return ret;
}
