/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATPwdChange {
    int facility;
    char oldPwd[21];
    char newPwd[23];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CPWDP2(struct ATCtx *at, void *args) __asm__("FUN_081162c4");

int ATCmd_CPWDP2(struct ATCtx *at, void *args)
{
    struct ATPwdChange d;
    unsigned int oldLen;
    unsigned int newLen;
    int rc;

    d.facility = 1;
    StarRec_PAL_memset(&d, 0, sizeof d);
    rc = AT_ParamString(args, 1, d.oldPwd, 19, &oldLen);
    if (rc == 0) {
        rc = AT_ParamString(args, 0, d.newPwd, 19, &newLen);
        if (rc == 0 && GRemoteCtrl_SendCmd(at->grc, 42, &d, sizeof d) == 0)
            rc = 2;
    }
    return AT_Result(at, rc);
}
