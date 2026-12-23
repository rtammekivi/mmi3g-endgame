#include "scp.h"

typedef struct SasItem {
    unsigned int kind;
    char *text;
    struct SasItem *next;
} SasItem;

typedef struct SasIf {
    void *fn[5];
    int (*send)(struct SasIf *self, char *text, int size, int *out);
} SasIf;

typedef struct SasSub {
    int a[4];
    int running;
    StarRec_PAL_Sema sema;
    int a24[2];
    int state;
    SasIf *iface;
} SasSub;

typedef struct SasOuter {
    void *fn[4];
    SasSub *data;
} SasOuter;

SasItem *sSasSub_PopTail(SasSub *s) __asm__("FUN_00038470");
void sSasSub_FreeItem(SasSub *s, SasItem *item) __asm__("FUN_00038400");
void *sSasSub_WorkThread(SasOuter *o) __asm__("FUN_00038540");

void *sSasSub_WorkThread(SasOuter *o)
{
    SasSub *s = NULL;
    int out = 0;
    SasItem *item;
    int rc;

    if (o == NULL) {
        return NULL;
    }
    s = o->data;
    if (s->iface == NULL || s->sema == NULL) {
        return NULL;
    }
    if (s->running == 0 && s->state != 4 && s->state != 3) {
        if (StarRec_PAL_SemaWait(s->sema) != 0) {
            return NULL;
        }
    }
    while (s->running == 1) {
        if (s->state == 3 || s->state == 4) {
            return NULL;
        }
        if (StarRec_PAL_SemaWait(s->sema) != 0) {
            return NULL;
        }
        item = sSasSub_PopTail(s);
        while (item != NULL) {
            if (item->kind > 1) {
                return NULL;
            }
            rc = s->iface->send(s->iface, item->text, StarRec_PAL_strlen(item->text) + 1, &out);
            sSasSub_FreeItem(s, item);
            if (rc == 9) {
                return NULL;
            }
            item = sSasSub_PopTail(s);
        }
    }
    return NULL;
}
