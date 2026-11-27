/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int GRemoteCtrl_Keypad(struct GRemoteCtrl *grc, void *args) __asm__("FUN_08114b3c");
int ATCmd_CKPDSet(struct ATCtx *at, void *args) __asm__("FUN_08116df8");

int ATCmd_CKPDSet(struct ATCtx *at, void *args)
{
    return GRemoteCtrl_Keypad(at->grc, args);
}
