/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATSlot {
    unsigned int id;
    char name[32];
    unsigned int value;
};

struct ATCfg {
    char pad0[0xa8];
    char fa8[0x168 - 0xa8];
    int f168;
    char pad16c[4];
    struct ATSlot slot[7];
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
void AT_Ok(struct ATCtx *at) __asm__("FUN_08114d30");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");

int ATCmd_CHDISet(struct ATCtx *at, void *args) __asm__("FUN_08115c94");

int ATCmd_CHDISet(struct ATCtx *at, void *args)
{
    unsigned int n;
    unsigned int len;
    int rc;

    rc = AT_ParamInt(args, 0, &n);
    if (rc != 0)
        goto out;
    if (n > 6) {
        rc = 5;
        goto out;
    }
    at->cfg->slot[n].id = n;
    rc = AT_ParamString(args, 1, at->cfg->slot[n].name, 8, &len);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 3, &at->cfg->slot[n].value);
    if (rc != 0)
        goto out;
    AT_Ok(at);
    if (--at->cfg->f168 == 0)
        GRemoteCtrl_SendCmd(at->grc, 89, at->cfg->fa8, 0);
out:
    return AT_Result(at, rc);
}
