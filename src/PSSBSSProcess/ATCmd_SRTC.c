/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATRingTone {
    unsigned char tone;
    int set;
};

int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_SRTC(struct ATCtx *at, void *args) __asm__("FUN_08116610");

int ATCmd_SRTC(struct ATCtx *at, void *args)
{
    struct ATRingTone d;
    int rc = 0;

    d.tone = 1;
    d.set = 1;
    if (GRemoteCtrl_SendCmd(at->grc, 1, &d, 2) == 0)
        rc = 2;
    return AT_Result(at, rc);
}
