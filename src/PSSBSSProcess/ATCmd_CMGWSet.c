/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamCount(void *args, int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CMGWSet(struct ATCtx *at, void *args) __asm__("FUN_08116b20");

int ATCmd_CMGWSet(struct ATCtx *at, void *args)
{
    char pdu[362];
    unsigned int count;
    unsigned int length;
    unsigned int stat;
    unsigned int len;
    int rc;

    rc = AT_ParamCount(args, (int *)&count);
    stat = 2;
    if (rc != 0)
        goto out;
    if (count - 2 > 1) {
        rc = 3;
        goto out;
    }
    rc = AT_ParamInt(args, 0, &length);
    if (rc != 0)
        goto out;
    if (count > 2) {
        rc = AT_ParamInt(args, 1, &stat);
        if (rc != 0)
            goto out;
        if (stat > 3) {
            rc = 3;
            goto out;
        }
    }
    rc = AT_ParamString(args, count - 1, pdu, 362, &len);
    if (rc != 0)
        goto out;
    if (GRemoteCtrl_SendCmd(at->grc, 55, pdu, stat) == 0)
        rc = 2;
out:
    return AT_Result(at, rc);
}
