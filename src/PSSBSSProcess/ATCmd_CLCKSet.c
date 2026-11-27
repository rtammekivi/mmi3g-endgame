/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATFacLock {
    unsigned char facility;
    unsigned char mode;
    unsigned char cls;
    char pwd[20];
};

extern char d_083a0907[] __asm__("d_083a0907");

int AT_ParamCount(void *args, int *count) __asm__("FUN_08158618");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_CLCKSet(struct ATCtx *at, void *args) __asm__("FUN_08116374");

int ATCmd_CLCKSet(struct ATCtx *at, void *args)
{
    char fac[4];
    struct ATFacLock d;
    unsigned int count;
    unsigned int len;
    unsigned int i;
    int rc;

    rc = AT_ParamCount(args, (int *)&count);
    if (rc != 0)
        goto out;
    rc = AT_ParamString(args, 0, fac, 3, &len);
    if (rc != 0)
        goto out;
    for (i = 0; i <= 8; i++)
        if (StarRec_PAL_strcmp(((const char *const *)(d_083a0907 + 0xfda5))[i], fac) == 0)
            break;
    if (i > 8) {
        rc = 3;
        goto out;
    }
    d.facility = i;
    rc = AT_ParamInt(args, 1, &i);
    if (rc != 0)
        goto out;
    d.mode = i;
    d.pwd[0] = 0;
    if (count > 2) {
        rc = AT_ParamString(args, 2, d.pwd, 20, &len);
        if (rc != 0)
            goto out;
    }
    d.cls = 0;
    if (count > 3) {
        rc = AT_ParamInt(args, 3, &i);
        if (rc != 0)
            goto out;
        d.cls = i;
    }
    if (GRemoteCtrl_SendCmd(at->grc, 39, &d, sizeof d) == 0)
        rc = 2;
out:
    return AT_Result(at, rc);
}
