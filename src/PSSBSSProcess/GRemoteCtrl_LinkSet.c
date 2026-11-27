/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "gremotectrl.h"

struct GRemoteCtrl_LinkObj {
    char pad0[0x5bc];
    int f5bc;
};

void GRemoteCtrl_LinkSet(struct GRemoteCtrl_LinkObj **link, int v) __asm__("FUN_08107574");

void GRemoteCtrl_LinkSet(struct GRemoteCtrl_LinkObj **link, int v)
{
    if (link != 0 && *link != 0)
        (*link)->f5bc = v;
}
