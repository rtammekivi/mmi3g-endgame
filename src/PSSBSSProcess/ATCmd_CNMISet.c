/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCfg {
    char pad0[0x44];
    unsigned int cnmi[5];
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n) __asm__("FUN_08048e38");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CNMISet(struct ATCtx *at, void *args) __asm__("FUN_081169c0");

int ATCmd_CNMISet(struct ATCtx *at, void *args)
{
    unsigned int v[5];
    int rc;

    if ((rc = AT_ParamInt(args, 0, &v[0])) != 0)
        goto out;
    if ((rc = AT_ParamInt(args, 1, &v[1])) != 0)
        goto out;
    if ((rc = AT_ParamInt(args, 2, &v[2])) != 0)
        goto out;
    if ((rc = AT_ParamInt(args, 3, &v[3])) != 0)
        goto out;
    if ((rc = AT_ParamInt(args, 4, &v[4])) != 0)
        goto out;
    if (v[0] != 2 || v[1] != 1 || v[2] != 0 || v[3] != 0 || v[4] != 0) {
        rc = 3;
        goto out;
    }
    StarRec_PAL_memcpy(at->cfg->cnmi, v, sizeof v);
    if (GRemoteCtrl_SendCmd(at->grc, 165, v, sizeof v) == 0)
        rc = 2;
out:
    return AT_Result(at, rc);
}
