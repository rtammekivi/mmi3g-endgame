#include "cc.h"

extern int StarRec_SRC_getUsedEntries(int src, int *n);

void cc_sample(CCH *h, long long *out) __asm__("FUN_00029e30");

void cc_sample(CCH *h, long long *out)
{
    CCT *g;
    int n;
    int src;
    long long pos;
    int busy;
    long long now;

    do {
        g = &h->t;
        pos = g->l52;
        src = h->src;
        busy = h->b4;
        *out = h->l20;
        g->w32 = h->w16;
        StarRec_SRC_getUsedEntries(src, &n);
        now = g->l52;
    } while ((busy != 0) | (pos != now));
    g->l36 = pos;
    h->w52 = (int)(n * 1000000LL / h->w40) - h->w36;
}
