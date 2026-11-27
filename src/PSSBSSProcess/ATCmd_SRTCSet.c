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

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_SRTCSet(struct ATCtx *at, void *args) __asm__("FUN_08116658");

int ATCmd_SRTCSet(struct ATCtx *at, void *args)
{
    unsigned int tone;
    unsigned int vol;
    unsigned int mode;
    struct ATRingTone d;
    int rc;

    rc = AT_ParamInt(args, 0, &tone);
    if (rc == 0) {
        rc = AT_ParamInt(args, 1, &vol);
        if (rc == 0) {
            rc = AT_ParamInt(args, 2, &mode);
            if (rc == 0) {
                d.tone = tone;
                d.set = 1;
                if (GRemoteCtrl_SendCmd(at->grc, 1, &d, 2) == 0)
                    rc = 2;
            }
        }
    }
    return AT_Result(at, rc);
}
