#include "cc.h"

typedef struct ChannelConfig {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    int w12;
    unsigned int w16;
    CCH *w20;
    unsigned int w24;
    unsigned int w28;
    int w32;
    int w36;
    int w40;
} ChannelConfig;

extern void *internStarRec_PAL_malloc(unsigned int n);
extern void *internStarRec_PAL_realloc(void *p, unsigned int n);
extern void internStarRec_PAL_free(void *p);

int StarRec_CC_ChannelAdd(CC *c, CCH **out, const ChannelConfig *g)
{
    CCH *h;
    CCH *master;
    int known;
    int i;
    CCH **p;

    {
        int ok = c != 0;

        if (!ok)
            return 4;
    }
    {
        int ok = out != 0;

        if (!ok)
            return 4;
    }
    {
        int ok = g != 0;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w0 - 1 <= 4095;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w4 - 8000 <= 37000;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w8 - 8000 <= 37000;

        if (!ok)
            return 4;
    }
    {
        int ok = (unsigned)g->w12 + 10000 <= 20000;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w16 <= 1;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w28 <= 1000;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w20 == 0 || (c->w12 != 0 ? g->w8 == g->w20->w40 : g->w4 == g->w20->w40);

        if (!ok)
            return 4;
    }
    {
        int ok = c->n == 0 || (c->w12 != 0 ? g->w4 == c->ch[0]->w44 : g->w8 == c->ch[0]->w44);

        if (!ok)
            return 4;
    }
    {
        int ok = g->w24 - 1 <= 99;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w16 == 0 || g->w20 == 0;

        if (!ok)
            return 4;
    }
    master = 0;
    known = g->w20 == 0;
    for (i = 0; i < c->n; i++) {
        CCH *o = c->ch[i];

        if (o->w56 != 0)
            master = o;
        known = known || g->w20 == o;
    }
    {
        int ok = master == 0 || g->w16 == 0 || (c->w12 != 0 ? g->w8 == master->w40 : g->w4 == master->w40);

        if (!ok)
            return 4;
    }
    {
        int ok = known;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w20 == 0 || g->w12 == g->w20->w36;

        if (!ok)
            return 4;
    }
    {
        int ok = master == 0 || g->w16 == 0 || master->w36 == g->w12;

        if (!ok)
            return 4;
    }
    {
        int ok = g->w20 == 0 || g->w0 == g->w20->w32;

        if (!ok)
            return 4;
    }
    {
        int ok = master == 0 || g->w16 == 0 || master->w32 == g->w0;

        if (!ok)
            return 4;
    }
    {
        int ok = c->w8 == 2;

        if (!ok)
            return 4;
    }
    h = internStarRec_PAL_malloc(sizeof(CCH));
    if (h == 0)
        return 1;
    p = internStarRec_PAL_realloc(c->ch, (c->n + 1) * sizeof(*p));
    if (p == 0) {
        internStarRec_PAL_free(h);
        return 1;
    }
    c->ch = p;
    p[c->n++] = h;
    h->b4 = 0;
    h->b5 = 0;
    h->c = c;
    h->w8 = g->w24;
    h->w12 = h->w8;
    h->w16 = 0;
    h->l20 = 0;
    h->w32 = g->w0;
    h->w36 = g->w12;
    h->src = 0;
    if (c->w12 != 0)
        h->w40 = g->w8;
    else
        h->w40 = g->w4;
    if (c->w12 != 0)
        h->w44 = g->w4;
    else
        h->w44 = g->w8;
    h->w48 = -1;
    h->w52 = -1;
    h->w60 = g->w20;
    h->w56 = g->w16;
    h->t.w0 = -1;
    h->t.w4 = 0;
    h->t.w8 = 0;
    h->t.w12 = -1;
    h->t.w20 = 0;
    h->t.w24 = 0;
    h->t.w28 = 0;
    h->t.w32 = -1;
    h->t.l36 = -1;
    h->t.w44 = g->w28;
    h->t.w16 = 0;
    h->t.w48 = h->w40 * 100;
    h->t.l52 = 0;
    h->t.w60 = g->w32;
    h->t.l64 = 0;
    h->t.w72 = 0;
    h->t.l76 = 0;
    h->t.w84 = g->w36;
    h->t.w88 = g->w40;
    h->t.w92 = -1;
    *out = h;
    return 0;
}
