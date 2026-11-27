/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_CMERRead(struct ATCtx *at, void *args) __asm__("FUN_08116e4c");

int ATCmd_CMERRead(struct ATCtx *at, void *args)
{
    int rc = 0;

    if (GRemoteCtrl_SendCmd(at->grc, 152, 0, 0) == 0)
        rc = 2;
    return AT_Result(at, rc);
}
