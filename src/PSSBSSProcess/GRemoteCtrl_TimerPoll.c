/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct GRemoteCtrl_TimerDef {
    unsigned int ms;
    void (*cb)(struct GRemoteCtrl *grc);
};

int GRemoteCtrl_TimerStart(struct GRemoteCtrl *grc, unsigned int idx) __asm__("FUN_0811b580");
extern const char d_083a0907[] __asm__("d_083a0907");

#define GRC_TIMERS ((const struct GRemoteCtrl_TimerDef *)(d_083a0907 + 0x1028d))

void GRemoteCtrl_TimerPoll(struct GRemoteCtrl *grc) __asm__("FUN_0811b610");

void GRemoteCtrl_TimerPoll(struct GRemoteCtrl *grc)
{
    unsigned int i;

    for (i = 0; i < 18; i++)
        if (GRC_TIMERS[i].ms == 0)
            GRC_TIMERS[i].cb(grc);
    GRemoteCtrl_TimerStart(grc, 0);
}
