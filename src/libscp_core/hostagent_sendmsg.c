#include "scp.h"

typedef struct HaGcf {
    int a0;
    int type;
    int a8;
    int a12;
    int a16;
    const char *name;
} HaGcf;

typedef struct HaCbs {
    void *a0;
    void *a4;
    void *a8;
    void (*shutdown)(void);
} HaCbs;

typedef struct HaConf {
    int a[12];
    int shutdown;
} HaConf;

typedef struct HaData {
    int a0;
    void *parser;
    int a8[8];
    MsgQueue *queue;
    int a44[3];
    HaCbs *cbs;
    int a60;
    HaConf conf;
} HaData;

typedef struct HostAgent {
    void *fn[4];
    HaData *data;
} HostAgent;

int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);
int GCFParse_ParseHeader(void *parser, char *text, HaGcf **gcf);
int GCFParse_ParseParameter(void *parser, char *text, HaGcf *gcf);
int GCFParse_FreeGCFStruct(void *parser, HaGcf *gcf);
int GCFStruct_GetIdentifier(HaGcf *gcf, const char *name, char **value);
int sHostAgent_SendMsg(HostAgent *o, char *text) __asm__("FUN_0001644c");
extern const char kAll[] __asm__("d_00043868") __attribute__((visibility("hidden")));
extern const char kMode[] __asm__("d_0004386c") __attribute__((visibility("hidden")));
extern const char kShutdown[] __asm__("d_00043874") __attribute__((visibility("hidden")));

static __inline__ int sHostAgent_CheckMsg(HaData *d, char *text)
{
    int ret = 0;
    HaGcf *gcf = NULL;
    char *mode = NULL;
    int rc;

    if (GCFParse_ParseHeader(d->parser, text, &gcf) != 0) {
        ret = 4;
    } else {
        if (gcf->type == 13 && d->conf.shutdown == 1 && d->cbs->shutdown != NULL) {
            d->cbs->shutdown();
        } else if (gcf->type == 12 && StarRec_PAL_strcmp(gcf->name, kAll) == 0) {
            if (GCFParse_ParseParameter(d->parser, text, gcf) == 0) {
                rc = GCFStruct_GetIdentifier(gcf, kMode, &mode);
                if (rc != 0) {
                    if (rc != 4) {
                        ret = 4;
                    }
                } else if (StarRec_PAL_strcmp(mode, kShutdown) == 0) {
                    d->conf.shutdown = 1;
                }
            } else {
                ret = 4;
            }
        }
        if (GCFParse_FreeGCFStruct(d->parser, gcf) != 0) {
            ret = 4;
        }
    }
    return ret;
}

int sHostAgent_SendMsg(HostAgent *o, char *text)
{
    int ret = 0;
    HaData *d;
    HaData *t;

    if (o == NULL) {
        ret = 2;
    } else if ((t = o->data) == NULL) {
        ret = 2;
    } else if (text == NULL) {
        ret = 2;
    } else {
        d = t;
        if (sHostAgent_CheckMsg(d, text) != 0 || MsgQueue_SendMsg(d->queue, text, 256) != 0) {
            ret = 4;
        }
    }
    return ret;
}
