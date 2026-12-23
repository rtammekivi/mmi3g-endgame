#include "scp.h"

typedef struct SasGcf {
    int a0;
    int type;
    int a8[3];
    char *name;
} SasGcf;

typedef struct SasIf {
    void *fn[4];
    int (*recv)(struct SasIf *self, char *text, int size, int *out);
    void *send;
    int (*poll)(struct SasIf *self, int *size);
} SasIf;

typedef struct SasRouter {
    int (*get)(struct SasRouter *self, int size, char **text);
    int (*put)(struct SasRouter *self, char *text);
    int (*post)(struct SasRouter *self, void *owner, char *text, int size);
} SasRouter;

struct SasOuter;

typedef struct SasSub {
    StarRec_PAL_Thread readThread;
    int reading;
    StarRec_PAL_Sema readSema;
    StarRec_PAL_Thread workThread;
    int running;
    StarRec_PAL_Sema sema;
    void *parser;
    SasRouter *router;
    int state;
    SasIf *iface;
    void *arg;
    char *name;
    void (*closed)(struct SasOuter *o, void *arg);
    void *closedArg;
    StarRec_PAL_Mutex mutex;
    void *jobs;
} SasSub;

typedef struct SasOuter {
    void *fn[4];
    SasSub *data;
} SasOuter;

int GCFParse_ParseHeader(void *parser, char *text, SasGcf **gcf);
int GCFParse_FreeGCFStruct(void *parser, SasGcf *gcf);
int GCFRouter_CheckGCFMsg(SasRouter *router, const char *text);
void sSasMsg_Report(SasOuter *o, const char *a, const char *b) __asm__("FUN_00038624");
void sSasMsg_Event(SasSub *d, const char *name, const char *desc, const char *reason) __asm__("FUN_00038764");
void *sSasSub_ReadThread(SasOuter *o) __asm__("FUN_000388cc");

void *sSasSub_ReadThread(SasOuter *o)
{
    SasSub *d = NULL;
    int out = 0;
    char *text = NULL;
    int size = 0;
    SasGcf *gcf;
    int rc;
    int ret;

    if (o == NULL || o->data == NULL || (d = o->data)->iface == NULL || d->readSema == NULL) {
        return NULL;
    }
    if (d->reading == 0 && d->state != 4 && d->state != 3) {
        if (StarRec_PAL_SemaWait(d->readSema) != 0) {
            return NULL;
        }
    }
    while (d->reading == 1 && d->state != 4 && d->state != 3) {
        rc = d->iface->poll(d->iface, &size);
        if (rc != 0) {
            if (rc == 9) {
                if (d->closed != NULL) {
                    d->closed(o, d->closedArg);
                    d->reading = 0;
                } else {
                    d->reading = 0;
                    return NULL;
                }
            }
        } else if (size != 0 && d->state != 4 && d->state != 3) {
            ret = d->router->get(d->router, size, &text);
            if (ret == 0) {
                rc = d->iface->recv(d->iface, text, size, &out);
                if (rc != 0) {
                    if (rc == 9) {
                        if (d->closed == NULL) {
                            return NULL;
                        }
                        d->closed(o, d->closedArg);
                        d->reading = 0;
                    }
                    d->router->put(d->router, text);
                } else if (d->router != NULL) {
                    if (d->state != 2) {
                        gcf = NULL;
                        ret = GCFParse_ParseHeader(d->parser, text, &gcf);
                        if (ret != 0) {
                            sSasMsg_Report(o, "Message is no GCFmessage:", text);
                            sSasMsg_Event(d, "ERROR", "NOT A GCF MESSAGE", text);
                            d->router->put(d->router, text);
                        } else if (gcf->type == 1) {
                            if (d->router->post(d->router, o, text, 256) != 0) {
                                d->router->put(d->router, text);
                            }
                            d->state = 2;
                            d->name = internStarRec_PAL_calloc(1, StarRec_PAL_strlen(gcf->name) + 1);
                            if (d->name != NULL) {
                                StarRec_PAL_strcpy(d->name, gcf->name);
                            }
                        } else {
                            sSasMsg_Report(o, "REGS is missing: ", text);
                            sSasMsg_Event(d, "ERROR", "REGS MUST BE COME FIRST", text);
                            d->router->put(d->router, text);
                        }
                        if (gcf != NULL) {
                            GCFParse_FreeGCFStruct(d->parser, gcf);
                        }
                    } else {
                        ret = GCFRouter_CheckGCFMsg(d->router, text);
                        if (ret != 0) {
                            sSasMsg_Event(d, "ERROR", "MESSAGE REJECTED BY ROUTER", text);
                            sSasMsg_Report(o, "MESSAGE REJECTED BY ROUTER:", text);
                            d->router->put(d->router, text);
                        } else if (d->router->post(d->router, o, text, 256) != 0) {
                            d->router->put(d->router, text);
                        }
                    }
                }
            }
        }
    }
    return NULL;
}
