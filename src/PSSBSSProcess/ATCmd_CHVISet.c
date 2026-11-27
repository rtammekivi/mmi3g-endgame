/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATSlot {
    int id;
    char pad4[36];
};

struct ATCfg {
    char pad0[0xac];
    int fac;
    char fb0[18];
    char fc2[15];
    char fd1[10];
    char fdb[15];
    char fea[10];
    char ff4[19];
    char f107[15];
    char f116[80];
    int f168;
    char pad16c[4];
    struct ATSlot slot[7];
};

struct ATCtx {
    char pad0[8];
    struct ATCfg *cfg;
    struct GRemoteCtrl *grc;
};

#define CHVI_3G ((const char *)0x0830483c)
#define CHVI_CODES ((const char *const *)0x083b0864)

int AT_ParamCount(void *args, int *count) __asm__("FUN_08158618");
int AT_ParamType(void *args, int idx, int *type) __asm__("FUN_08158650");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int AT_Exec(struct ATCtx *at, unsigned int cmd) __asm__("FUN_08114c40");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
void GRemoteCtrl_LinkSet(struct GRemoteCtrl *grc, int v) __asm__("FUN_08107574");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");

int ATCmd_CHVISet(struct ATCtx *at, void *args) __asm__("FUN_08115968");

int ATCmd_CHVISet(struct ATCtx *at, void *args)
{
    int count;
    int type;
    unsigned int mode;
    unsigned int vol;
    unsigned int len;
    unsigned int region;
    int idx = 0;
    int rc;
    int is3G;
    unsigned int i;

    rc = AT_ParamCount(args, &count);
    mode = -1;
    if (rc != 0)
        goto out;
    at->cfg->fac = 0;
    AT_ParamType(args, 1, &type);
    if (type == 2) {
        idx = 1;
        rc = AT_ParamInt(args, 0, &mode);
        if (rc != 0)
            goto out;
        if (mode > 1) {
            rc = 3;
            goto out;
        }
    }
    rc = AT_ParamInt(args, idx++, &vol);
    if (rc != 0)
        goto out;
    at->grc->cfg.fcc = vol;
    if (vol > 200) {
        at->cfg->fac = 1;
        rc = 3;
        goto out;
    }
    if (vol > 199)
        GRemoteCtrl_LinkSet(at->grc, 1);
    else
        GRemoteCtrl_LinkSet(at->grc, 0);
    if (GRemoteCtrl_SendCmd(at->grc, 5, &vol, 1) == 0)
        goto out;
    if ((rc = AT_ParamString(args, idx++, at->cfg->fb0, 18, &len)) != 0)
        goto out;
    if ((rc = AT_ParamString(args, idx++, at->cfg->fc2, 15, &len)) != 0)
        goto out;
    if ((rc = AT_ParamString(args, idx++, at->cfg->fd1, 10, &len)) != 0)
        goto out;
    if ((rc = AT_ParamString(args, idx++, at->cfg->fdb, 15, &len)) != 0)
        goto out;
    if ((rc = AT_ParamString(args, idx++, at->cfg->fea, 10, &len)) != 0)
        goto out;
    if ((rc = AT_ParamString(args, idx++, at->cfg->ff4, 19, &len)) != 0)
        goto out;
    if ((rc = AT_ParamString(args, idx++, at->cfg->f107, 15, &len)) != 0)
        goto out;
    if ((rc = AT_ParamInt(args, idx++, &region)) != 0)
        goto out;
    if (region > 7) {
        rc = 5;
        goto out;
    }
    at->cfg->f168 = region;
    if (count == 11)
        rc = AT_ParamString(args, idx, at->cfg->f116, 80, &len);
    else
        at->cfg->f116[0] = 0;
    if (rc != 0)
        goto out;
    is3G = StarRec_PAL_strstr(at->cfg->f116, CHVI_3G) != 0;
    switch (mode) {
    case 0:
        if (!is3G)
            at->cfg->fac = 1;
        else {
            for (len = 0; len <= 2; len++)
                if (StarRec_PAL_strncmp(CHVI_CODES[len], at->cfg->fea, StarRec_PAL_strlen(CHVI_CODES[len])) == 0)
                    break;
            if (len > 2) {
                at->cfg->fac = 1;
                if (vol == 200)
                    at->cfg->fac = 0;
            }
        }
        break;
    case 1:
        if (vol < 200 || !is3G)
            at->cfg->fac = 1;
        else
            at->cfg->fac = 0;
        break;
    }
    if (AT_Exec(at, 113) != 0)
        rc = 2;
    for (i = 0; i < 7; i++)
        at->cfg->slot[i].id = -1;
    GRemoteCtrl_SendCmd(at->grc, 122, 0, 0);
out:
    return AT_Result(at, rc);
}
