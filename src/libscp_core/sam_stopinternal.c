#include "scp.h"

typedef struct SamChan {
    void *chan;
    const char *name;
    int (*deinit)(struct SamChan *c);
    struct SamChan *next;
} SamChan;

typedef struct SamAddon {
    const char *name;
    int a4;
    int (*deinit)(int *p);
    struct SamAddon *next;
} SamAddon;

typedef struct SamIf {
    int a0;
    int (*stop)(void *a, int b);
} SamIf;

typedef struct SamStop {
    int a0;
    SamIf *iface;
    void *router;
    int a12;
    SamChan *chans;
    void **a20;
    int a24;
    int a28;
    int a32;
    int ready;
    SamAddon *addons;
} SamStop;

int StarRec_PAL_printf(const char *format, ...);
int GCFRouter_RemoveChannel(void *router, void *chan);
int GCFRouter_DeInit(void *router);
int sSAM_StopInternal(SamStop *sam) __asm__("FUN_00020d40");

int sSAM_StopInternal(SamStop *sam)
{
    int ret = 0;
    SamChan *c;
    SamAddon *a;

    if (sam == NULL) {
        ret = 1;
    } else {
        if (sam->a20 != NULL && sam->iface->stop != NULL) {
            sam->iface->stop(*sam->a20, 0);
        }
        c = sam->chans;
        while (c != NULL && ret == 0) {
            if (GCFRouter_RemoveChannel(sam->router, c->chan) != 0) {
                ret = 3;
            } else {
                c = c->next;
            }
        }
        if (ret != 0) {
            return ret;
        }
        if (GCFRouter_DeInit(&sam->router) != 0) {
            ret = 3;
        } else {
            sam->a20 = NULL;
            c = sam->chans;
            while (c != NULL && ret == 0) {
                if (c->deinit(c) != 0) {
                    ret = 3;
                } else {
                    StarRec_PAL_printf("Channel '%s' is deinitialized.\n", c->name);
                    sam->chans = c->next;
                    internStarRec_PAL_free(c);
                }
                c = sam->chans;
            }
            a = sam->addons;
            while (a != NULL && ret == 0) {
                if (a->deinit(&a->a4) != 0) {
                    ret = 3;
                } else {
                    StarRec_PAL_printf("Addon '%s' is deinitialized.\n", a->name);
                    sam->addons = a->next;
                    internStarRec_PAL_free(a);
                }
                a = sam->addons;
            }
            if (ret == 0) {
                sam->ready = 1;
            }
        }
    }
    return ret;
}
