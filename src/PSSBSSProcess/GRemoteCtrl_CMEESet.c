/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx;

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int GRemoteCtrl_CMEESet(struct GRemoteCtrl *grc, void *args) __asm__("FUN_081149ec");

int GRemoteCtrl_CMEESet(struct GRemoteCtrl *grc, void *args)
{
    unsigned int mode;
    int ret;

    if (grc == 0)
        return 1;
    ret = AT_ParamInt(args, 0, &mode);
    if (ret == 0)
        GRemoteCtrl_SendCmd(grc, 71, &mode, 4);
    return AT_Result((struct ATCtx *)grc->link, ret);
}
