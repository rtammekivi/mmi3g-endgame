/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATCallForward {
    unsigned int reason;
    unsigned int mode;
    unsigned char cls;
    char number[40];
    unsigned char time;
    unsigned char type;
};

int AT_ParamCount(void *args, int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CCFCSet(struct ATCtx *at, void *args) __asm__("FUN_081164b4");

int ATCmd_CCFCSet(struct ATCtx *at, void *args)
{
    struct ATCallForward d;
    unsigned int count;
    unsigned int v;
    unsigned int len;
    int rc;

    rc = AT_ParamCount(args, (int *)&count);
    if (rc != 0)
        goto out;
    rc = AT_ParamInt(args, 0, &v);
    if (rc != 0)
        goto out;
    if (v > 5) {
        rc = 3;
        goto out;
    }
    d.reason = v;
    rc = AT_ParamInt(args, 1, &v);
    if (rc != 0)
        goto out;
    if (v > 4) {
        rc = 3;
        goto out;
    }
    d.number[0] = 0;
    d.mode = v;
    if (count > 2) {
        rc = AT_ParamString(args, 2, d.number, 40, &len);
        if (rc != 0)
            goto out;
    }
    d.type = 0;
    if (count > 4) {
        rc = AT_ParamInt(args, 3, &v);
        if (rc != 0)
            goto out;
        d.type = v;
    }
    d.cls = 0;
    if (count > 4) {
        rc = AT_ParamInt(args, 4, &v);
        if (rc != 0)
            goto out;
        d.cls = v;
    }
    if (rc == 0) {
        d.time = 0;
        if (count > 5) {
            rc = AT_ParamInt(args, 5, &v);
            if (rc != 0)
                goto out;
            d.time = v;
        }
        if (GRemoteCtrl_SendCmd(at->grc, 40, &d, sizeof d) == 0)
            rc = 2;
    }
out:
    return AT_Result(at, rc);
}
