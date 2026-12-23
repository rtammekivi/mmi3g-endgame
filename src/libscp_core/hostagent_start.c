#include "scp.h"

struct HostAgent;

typedef struct HaMem {
    int (*alloc)(struct HaMem *m, int size, char **out);
} HaMem;

typedef struct HaHandle {
    void *a0;
    int (*close)(struct HaHandle *h);
} HaHandle;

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
    void *cfg;
    int optional;
    int a64[9];
    char **regMsgList;
    char **runMsgList;
} HaData;

typedef struct HostAgent {
    void *fn[4];
    HaData *data;
} HostAgent;

int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);
int sHostAgent_SendRunMsgs(HaData *d, char **list) __asm__("FUN_000161f8");
void sHostAgent_ReceiveThread(void *arg) __asm__("FUN_000169a0") __attribute__((visibility("hidden")));
void sHostAgent_SendThread(void *arg) __asm__("FUN_00016bac") __attribute__((visibility("hidden")));
void sHostAgent_MsgThread(void *arg) __asm__("FUN_00016720") __attribute__((visibility("hidden")));
int sHostAgent_Start(HostAgent *agent) __asm__("FUN_000162d8");

int sHostAgent_Start(HostAgent *agent)
{
    int ret = 0;
    int started = 0;
    char *text = NULL;
    HaData *d;
    HaData *t;
    char **list;
    char **l;

    if (agent == NULL || (t = agent->data) == NULL) {
        ret = 2;
    } else {
        d = t;
        d->stopped = 0;
        if (d->handle != NULL) {
            int rc = 0;
            int status = 0;

            if (StarRec_PAL_ThreadCreate(d->ddsReceive, sHostAgent_ReceiveThread, agent) != 0) {
                rc = 4;
            } else if (StarRec_PAL_SemaWait(d->sema) != 0) {
                rc = 4;
            } else if (d->running != 1) {
                d->handle->close(d->handle);
                StarRec_PAL_ThreadWait(d->ddsReceive, &status);
                rc = 4;
            }
            if (rc != 0) {
                if (d->optional == 0) {
                    ret = 4;
                }
            } else {
                started = 1;
                if (StarRec_PAL_ThreadCreate(d->ddsSend, sHostAgent_SendThread, agent) != 0) {
                    ret = 4;
                }
            }
        }
        if (ret == 0 && started != 1) {
            if (d->runMsgList != NULL) {
                if (sHostAgent_SendRunMsgs(d, d->runMsgList) != 0) {
                    ret = 4;
                }
            }
            if (ret == 0) {
                if ((l = d->regMsgList) != NULL) {
                    list = l;
                    while (*list != NULL) {
                        if (d->mem->alloc(d->mem, StarRec_PAL_strlen(*list), &text) != 0) {
                            ret = 4;
                            continue;
                        }
                        StarRec_PAL_strcpy(text, *list);
                        if (MsgQueue_SendMsg(d->queue, text, 256) != 0) {
                            ret = 4;
                        }
                        list++;
                    }
                }
                if (StarRec_PAL_ThreadCreate(d->msgList, sHostAgent_MsgThread, agent) != 0) {
                    ret = 4;
                }
            }
        }
    }
    return ret;
}
