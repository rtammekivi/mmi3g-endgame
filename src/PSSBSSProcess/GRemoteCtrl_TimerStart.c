/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct GRemoteCtrl_TimerDef {
    unsigned int ms;
    void (*cb)(struct GRemoteCtrl *grc);
};

int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
extern const char d_083a0907[] __asm__("d_083a0907");

#define GRC_TIMERS ((const struct GRemoteCtrl_TimerDef *)(d_083a0907 + 0x1028d))

int GRemoteCtrl_TimerStart(struct GRemoteCtrl *grc, unsigned int idx) __asm__("FUN_0811b580");

int GRemoteCtrl_TimerStart(struct GRemoteCtrl *grc, unsigned int idx)
{
    if (GRC_TIMERS[idx].ms != 0 && idx < 18)
        Timer_Start(grc->cfg.timer[idx], GRC_TIMERS[idx].ms);
}
