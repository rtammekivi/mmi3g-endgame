/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-if-conversion */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATArgs {
    char *buf;
    unsigned int size;
    int count;
};

int AT_ArgsInit(struct ATArgs *a, char *buf, unsigned int size) __asm__("FUN_081581d8");
int AT_Parse(struct ATCtx *at, const char *s, unsigned int len, int *cmd, struct ATArgs *args) __asm__("FUN_08157908");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
void AT_Ok(struct ATCtx *at) __asm__("FUN_08114d30");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int RcssSwDl_CheckActivate(struct GRemoteCtrl *grc, const char *line) __asm__("FUN_081003f0");

extern int (*const AT_cmdTable[])(struct ATCtx *at, struct ATArgs *args) __asm__("d_083b06d0");

int AT_Process(struct ATCtx *at, const char *line, unsigned int len) __asm__("FUN_08114d48");

int AT_Process(struct ATCtx *at, const char *const line, unsigned int len)
{
    char buf[600];
    struct ATArgs args;
    int cmd;
    int ret;

    if (AT_ArgsInit(&args, buf, sizeof(buf)) != 0)
        goto fail;
    if (len <= 2) {
        if (line[0] == 0 || line[1] == 0) {
            AT_Error(at, 500);
            return 1;
        }
        int r;
        r = 1;
        if (GRemoteCtrl_SendCmd(at->grc, 4, 0, 0) == 0)
            AT_Error(at, 100);
        else
            r = 0;
        ret = 0;
        if (r == 0)
            goto out;
        __asm__ volatile ("");
        goto fail;
    }
    switch (AT_Parse(at, line + 2, len - 2, &cmd, &args)) {
    case 0:
        if (at->grc->cfg.f7c != 0) {
            AT_Ok(at);
            goto ok;
        }
        if (AT_cmdTable[cmd](at, &args) != 0)
            goto fail;
    ok:
        ret = 0;
    out:
        return ret;
    case 5:
        if (RcssSwDl_CheckActivate(at->grc, line) != 0)
            return 1;
        AT_Error(at, 500);
        return 1;
    default:
        if (RcssSwDl_CheckActivate(at->grc, line) != 0)
            return 1;
    }
fail:
    AT_Error(at, 100);
    return 1;
}
