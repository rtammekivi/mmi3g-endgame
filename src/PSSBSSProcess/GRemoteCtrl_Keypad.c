/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_KeypadApply(struct GRemoteCtrl *grc) __asm__("FUN_08114a40");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int GRemoteCtrl_Keypad(struct GRemoteCtrl *grc, void *args) __asm__("FUN_08114b3c");

int GRemoteCtrl_Keypad(struct GRemoteCtrl *grc, void *args)
{
    unsigned int value;
    int ret;

    if (grc == 0)
        return 1;
    ret = AT_ParamInt(args, 0, &value);
    if (ret == 0) {
        grc->cfg.f64 = value;
        GRemoteCtrl_KeypadApply(grc);
    }
    return AT_Result((struct ATCtx *)grc->link, ret);
}
