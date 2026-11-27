/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

struct simap_chan {
    char pad[0x1c];
    char ch[4];
};

int simap_chCredit(void *ch, unsigned char n) __asm__("FUN_081f4234");
void *simap_evCbSet(void (*cb)(void *p, int a)) __asm__("FUN_0821180c");
int simap_evCbClear(void *h) __asm__("FUN_08211830");
int simap_credit(struct simap_chan *c) __asm__("FUN_08211854");

void *simap_evCbSet(void (*cb)(void *p, int a))
{
    void *h;

    if (simap_evCb == 0) {
        simap_evCb = cb;
        h = &simap_evCb;
    } else
        h = 0;
    return h;
}

int simap_evCbClear(void *h)
{
    if (simap_evCb == 0)
        return 5;
    simap_evCb = 0;
    return 0;
}

int simap_credit(struct simap_chan *c)
{
    int ret = 0;

    if (c == 0)
        return 3;
    if (simap_chCredit(c->ch, 1) != 0)
        ret = 5;
    return ret;
}
