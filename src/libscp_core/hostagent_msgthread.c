#include "scp.h"

typedef struct HaGcf {
    int kind;
    int type;
    int a8;
    int a12;
    const char **source;
    const char *name;
} HaGcf;

typedef struct HostAgent HostAgent;

typedef struct HaMem {
    int (*alloc)(struct HaMem *m, int size, char **out);
    int (*free)(struct HaMem *m, void *p);
    int (*send)(struct HaMem *m, HostAgent *agent, void *msg, int timeout);
} HaMem;

typedef struct HaWait {
    int count;
    const char **names;
    char **msgList;
    struct HaWait *next;
} HaWait;

typedef struct HaData {
    HaMem *mem;
    void *parser;
    void *handle;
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
    int a64[3];
    HaWait *waits;
    int a80[5];
    char **regMsgList;
    char **runMsgList;
    char **readyMsgList;
} HaData;

struct HostAgent {
    void *fn[4];
    HaData *data;
};

int MsgQueue_ReceiveMsg(MsgQueue *q, void **msg);
int GCFParse_ParseHeader(void *parser, char *text, HaGcf **gcf);
int GCFParse_ParseParameter(void *parser, char *text, HaGcf *gcf);
int GCFParse_FreeGCFStruct(void *parser, HaGcf *gcf);
int GCFStruct_GetIdentifier(HaGcf *gcf, const char *name, char **value);
int sQueue_Add(void *m, const char *key, void *value, void **out) __asm__("FUN_0001778c");
int sLocked_RemoveByName(void *o, const char *name, void **out) __asm__("FUN_000178c4");
int sHostAgent_SendRunMsgs(HaData *d, char **list) __asm__("FUN_000161f8");
int sHostAgent_MsgThread(HostAgent *agent) __asm__("FUN_00016720") __attribute__((visibility("hidden")));

int sHostAgent_MsgThread(HostAgent *agent)
{
    int ret = 0;
    char *id = NULL;
    void *msg;
    void *out;
    HaGcf *gcf = NULL;
    char *text = NULL;
    int done;
    HaData *d;
    HaData *t;
    HaWait *w;
    const char **p;
    const char *name;

    out = NULL;
    msg = NULL;
    done = 0;
    if (agent != NULL && (t = agent->data) != NULL) {
        d = t;
        do {
            gcf = NULL;
            text = NULL;
            out = NULL;
            msg = NULL;
            id = NULL;
            if (MsgQueue_ReceiveMsg(d->queue, (void **)&text) != 0) {
                ret = 4;
            }
            if (text == NULL) {
                done = 1;
            } else {
                if (GCFParse_ParseHeader(d->parser, text, &gcf) != 0) {
                    ret = 4;
                } else {
                    switch (gcf->kind) {
                    case 1:
                    case 3:
                    case 4:
                        if (sQueue_Add(d->pool, *gcf->source, text, &out) != 0) {
                            ret = 4;
                        } else {
                            text = NULL;
                            if (out != NULL) {
                                if (d->mem->free(d->mem, out) != 0) {
                                    ret = 4;
                                }
                            }
                        }
                        break;
                    case 5:
                        switch (gcf->type) {
                        case 8:
                            if (sQueue_Add(d->pool, gcf->name, text, &out) != 0) {
                                ret = 4;
                            } else {
                                text = NULL;
                                if (out != NULL) {
                                    if (d->mem->free(d->mem, out) != 0) {
                                        ret = 4;
                                    }
                                }
                            }
                            break;
                        case 1:
                            if (sLocked_RemoveByName(d->pool, gcf->name, &msg) != 0) {
                                ret = 4;
                            } else if (msg != NULL) {
                                if (d->mem->send(d->mem, agent, msg, 256) != 0) {
                                    ret = 4;
                                }
                            }
                            break;
                        case 3:
                            if (GCFParse_ParseParameter(d->parser, text, gcf) != 0) {
                                ret = 4;
                            } else if (GCFStruct_GetIdentifier(gcf, "CALL", &id) != 0) {
                                ret = 4;
                            } else {
                                do {
                                    msg = NULL;
                                    if (sLocked_RemoveByName(d->pool, id, &msg) != 0) {
                                        ret = 4;
                                    } else if (msg != NULL) {
                                        if (d->mem->send(d->mem, agent, msg, 256) != 0) {
                                            ret = 4;
                                        }
                                    }
                                } while (msg != NULL);
                            }
                            break;
                        case 13:
                            if (d->readyMsgList != NULL) {
                                if (sHostAgent_SendRunMsgs(d, d->readyMsgList) != 0) {
                                    ret = 4;
                                }
                            }
                            break;
                        case 7:
                            for (w = d->waits; w != NULL; w = w->next) {
                                if (w->count != 0) {
                                    p = w->names;
                                    while (p != NULL && *p != NULL && w->count != 0) {
                                        name = *p;
                                        p++;
                                        if (StarRec_PAL_strcmp(gcf->name, name) == 0) {
                                            w->count--;
                                            if (w->count == 0) {
                                                if (sHostAgent_SendRunMsgs(d, w->msgList) != 0) {
                                                    ret = 4;
                                                }
                                            }
                                            p = NULL;
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        break;
                    }
                    if (GCFParse_FreeGCFStruct(d->parser, gcf) != 0) {
                        ret = 4;
                    }
                }
                if (text != NULL) {
                    if (d->mem->free(d->mem, text) != 0) {
                        ret = 4;
                    }
                }
            }
        } while ((ret == 0) & (done != 1));
    }
    return 0;
}
