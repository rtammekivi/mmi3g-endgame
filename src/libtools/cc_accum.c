#include "cc.h"

extern void cc_sample(CCH *h, long long *time) __asm__("FUN_00029e30");
extern int microsec_diff(CC *c, long long a, long long b) __asm__("FUN_00029c08");

void cc_accum(CCH *h, long long start) __asm__("FUN_00029ed8");

void cc_accum(CCH *h, long long start)
{
    long long time;

    cc_sample(h, &time);
    h->w48 = h->w52;
    if (h->t.w84) {
        if (h->t.w72)
            h->w48 += 10000000;
    } else {
        h->w48 += microsec_diff(h->c, start, time);
    }
}
