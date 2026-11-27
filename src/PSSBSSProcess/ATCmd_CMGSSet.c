/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CMGSSet(struct ATCtx *at, void *args) __asm__("FUN_08116a90");

int ATCmd_CMGSSet(struct ATCtx *at, void *args)
{
    char pdu[361];
    unsigned int length;
    unsigned int len;
    int rc;

    rc = AT_ParamInt(args, 0, &length);
    if (rc == 0) {
        rc = AT_ParamString(args, 1, pdu, 361, &len);
        if (rc == 0 && GRemoteCtrl_SendCmd(at->grc, 52, pdu, len + 1) == 0)
            rc = 2;
    }
    return AT_Result(at, rc);
}
