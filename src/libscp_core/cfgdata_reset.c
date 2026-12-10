#include "scp.h"

typedef struct CfgState {
    int a0[2];
    void *p8;
    int a12[2];
    void *s20;
    void *s24;
    void *s28;
    void *s32;
    void *gcf;
    int s40;
    int a44[2];
    int s52;
} CfgState;

typedef struct CfgHolder {
    int a[9];
    int x36;
    int a40;
    int x44;
    int a48[4];
    CfgState d;
} CfgHolder;

void internStarRec_PAL_free(void *p);
int GCFStruct_FreeGCFStruct(void *gcf);
int sCfgHolder_Quiesce(CfgHolder *h) __asm__("FUN_0002cd5c");
int sCfgHolder_Reset(CfgHolder *h) __asm__("FUN_0002ce44");

int sCfgHolder_Reset(CfgHolder *h)
{
    int ret = 0;
    CfgState *d;

    if (h == NULL) {
        ret = 1;
    } else if (sCfgHolder_Quiesce(h) != 0) {
        ret = 7;
    } else {
        d = &h->d;
        if (d->s20 != NULL) {
            internStarRec_PAL_free(d->s20);
            d->s20 = NULL;
        }
        if (d->s24 != NULL) {
            internStarRec_PAL_free(d->s24);
            d->s24 = NULL;
        }
        if (d->s28 != NULL) {
            internStarRec_PAL_free(d->s28);
            d->s28 = NULL;
        }
        if (d->s32 != NULL) {
            internStarRec_PAL_free(d->s32);
            d->s32 = NULL;
        }
        if (d->gcf != NULL) {
            if (GCFStruct_FreeGCFStruct(d->gcf) != 0) {
                ret = 7;
            } else {
                d->gcf = NULL;
            }
        }
        h->x36 = 0;
        h->d.s40 = 0;
        h->x44 = 1;
        h->d.p8 = NULL;
        h->d.s52 = 0;
    }
    return ret;
}
