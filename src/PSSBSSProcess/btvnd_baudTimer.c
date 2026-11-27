/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

struct btvnd_timer {
    struct dl dl;
    unsigned int arg;
    void (*cb)(struct btvnd_timer *t);
};

void bt_coreOpDone(unsigned short op) __asm__("FUN_081ea7a8");
void btvnd_baudTimer(struct btvnd_timer *t) __asm__("FUN_082131c8");

void btvnd_baudTimer(struct btvnd_timer *t)
{
    bt_coreOpDone(t->arg);
}
