#include "cdchannel.h"

typedef struct DsItem {
    int a0[3];
    struct DsItem *next;
} DsItem;

typedef struct DsList {
    int a0;
    char *name;
    DsItem *first;
    DsItem *second;
    struct DsList *next;
} DsList;

typedef struct DsDesc {
    const char *name;
    void *init;
    int (*deinit)(void **inst);
    void *arg;
} DsDesc;

typedef struct DsComp {
    void **insts;
    DsDesc *desc;
    unsigned int count;
    struct DsComp *next;
} DsComp;

typedef struct DsService {
    int a0;
    char *name;
    void *gcf;
    DsComp *comps;
    DsList *calls;
    DsList *ctrls;
    DsList *notifs;
    DsList *events;
    DsItem *items;
    struct DsService *next;
} DsService;

typedef struct DsDisp {
    CDChannel *chan;
    void *cfg;
    int a8;
    void *parser;
    DsService *services;
} DsDisp;

int SSSConfigMgr_Free(void **c);
int GCFParse_FreeGCFStruct(void *parser, void *gcf);
int sCDispatcher_DeInitServices(DsDisp *d) __asm__("FUN_00012868");

static const char configFreeFailed[] __attribute__((aligned(4))) = "sCDispatcher_DeInitServices(): SSSConfigMgr_Free() failed.";
static const char compDeInitFailed[] __attribute__((aligned(4))) = "sCDispatcher_DeInitServices(): svcCompDeInit() failed.";
static const char freeGcfFailed[] __attribute__((aligned(4))) = "sCDispatcher_DeInitServices(): GCFParse_FreeGCFStruct() failed.";

int sCDispatcher_DeInitServices(DsDisp *d)
{
    DsService *s;
    DsComp *c;
    DsList *l;
    DsItem *it;
    void **insts;
    unsigned int i;

    if (d == NULL) {
        return 2;
    }
    while (d->services != NULL) {
        s = d->services;
        while (s->comps != NULL) {
            c = s->comps;
            insts = c->insts;
            if (insts != NULL) {
                for (i = 0; i < c->count; i++) {
                    if (c->desc->deinit(&insts[i]) != 0) {
                        CDChannel_SendError2Router(d->chan, compDeInitFailed);
                        return 4;
                    }
                }
                internStarRec_PAL_free(insts);
            }
            s->comps = s->comps->next;
            internStarRec_PAL_free(c);
        }
        while (s->calls != NULL) {
            l = s->calls;
            while (l->second != NULL) {
                it = l->second;
                l->second = it->next;
                internStarRec_PAL_free(it);
            }
            while (l->first != NULL) {
                it = l->first;
                l->first = it->next;
                internStarRec_PAL_free(it);
            }
            s->calls = s->calls->next;
            internStarRec_PAL_free(l->name);
            internStarRec_PAL_free(l);
        }
        while (s->ctrls != NULL) {
            l = s->ctrls;
            while (l->first != NULL) {
                it = l->first;
                l->first = it->next;
                internStarRec_PAL_free(it);
            }
            while (l->second != NULL) {
                it = l->second;
                l->second = it->next;
                internStarRec_PAL_free(it);
            }
            s->ctrls = s->ctrls->next;
            internStarRec_PAL_free(l->name);
            internStarRec_PAL_free(l);
        }
        while (s->notifs != NULL) {
            l = s->notifs;
            while (l->first != NULL) {
                it = l->first;
                l->first = it->next;
                internStarRec_PAL_free(it);
            }
            while (l->second != NULL) {
                it = l->second;
                l->second = it->next;
                internStarRec_PAL_free(it);
            }
            s->notifs = s->notifs->next;
            internStarRec_PAL_free(l->name);
            internStarRec_PAL_free(l);
        }
        while (s->events != NULL) {
            l = s->events;
            while (l->first != NULL) {
                it = l->first;
                l->first = it->next;
                internStarRec_PAL_free(it);
            }
            while (l->second != NULL) {
                it = l->second;
                l->second = it->next;
                internStarRec_PAL_free(it);
            }
            s->events = s->events->next;
            internStarRec_PAL_free(l->name);
            internStarRec_PAL_free(l);
        }
        while (s->items != NULL) {
            it = s->items;
            s->items = it->next;
            internStarRec_PAL_free(it);
        }
        if (s->gcf != NULL) {
            if (GCFParse_FreeGCFStruct(d->parser, s->gcf) != 0) {
                CDChannel_SendError2Router(d->chan, freeGcfFailed);
                return 4;
            }
        }
        d->services = d->services->next;
        internStarRec_PAL_free(s->name);
        internStarRec_PAL_free(s);
    }
    if (d->cfg != NULL) {
        if (SSSConfigMgr_Free(&d->cfg) != 0) {
            CDChannel_SendError2Router(d->chan, configFreeFailed);
            return 4;
        }
    }
    return 0;
}
