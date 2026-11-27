/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCmdEntry {
    unsigned int cmd;
    void (*fn)(struct GRemoteCtrl *grc, const void *data, int len);
};

int AT_Command(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_08118fbc");

extern char d_083a0907[] __asm__("d_083a0907");

int AT_Command(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len)
{
    struct ATCmdEntry *p;

    for (p = (struct ATCmdEntry *)(d_083a0907 + 0xff9d); p->cmd != 0 || p->fn != 0; p++) {
        if (p->cmd == cmd) {
            if (p->fn != 0)
                p->fn(grc, data, len);
            return 1;
        }
    }
    return 0;
}
