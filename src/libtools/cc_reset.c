#include "cc.h"

extern int src_queue_clear(int q);
extern int StarRec_SRC_Write_setParam(int s, int id, int v);
extern int StarRec_SRC_Read_setParam(int s, int id, int v);

int StarRec_CC_Reset(CC *c)
{
    int ok = c != 0;
    int i;

    if (!ok)
        return 4;
    c->w8 = 1;
    c->w52 = -1;
    c->s.w20 = 0;
    c->s.w28 = 0;
    c->s.w12 = 0;
    c->s.w32 = 0;
    c->s.w24 = 0;
    c->s.w16 = 0;
    c->w356 = 0;
    for (i = 0; i < c->n; i++) {
        CCH *h = c->ch[i];
        int rate;
        int v = h->w12;
        int q = h->src;

        h->w8 = v;
        h->w16 = 0;
        h->t.w28 = 0;
        h->l20 = 0;
        if (src_queue_clear(q) != 0)
            return 4;
        rate = h->w40;
        if (c->w12 != 0) {
            if (StarRec_SRC_Write_setParam(h->src, 3, rate) != 0)
                return 4;
        } else if (StarRec_SRC_Read_setParam(h->src, 2, rate) != 0)
            return 4;
        h->t.w4 = 0;
        h->t.w8 = 0;
        h->t.w16 = 0;
        h->t.w20 = 0;
        h->t.w48 = h->w40 * 100;
        h->t.l52 = 0;
        h->t.w24 = 0;
        h->t.l64 = 0;
        h->t.w72 = 0;
        h->t.l76 = 0;
        h->t.w92 = -1;
    }
    return 0;
}
