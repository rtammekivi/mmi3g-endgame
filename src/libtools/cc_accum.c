#include "cc.h"

extern void cc_sample(CCH *h, long long *time) __asm__("FUN_00029e30");
extern int cc_time_diff(int a, int b, int c, long long time) __asm__("FUN_00029c08");

void cc_accum(CCH *h, int a, int b) __asm__("FUN_00029ed8");

void cc_accum(CCH *h, int a, int b)
{
    long long time;

    cc_sample(h, &time);
    h->w48 = h->w52;
    if (h->t.w84) {
        if (h->t.w72)
            h->w48 += 10000000;
    } else {
        h->w48 += cc_time_diff(h->w0, a, b, time);
    }
}
