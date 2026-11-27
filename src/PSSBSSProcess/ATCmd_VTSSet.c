/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");
int ATCmd_VTSSet(struct ATCtx *at, void *args) __asm__("FUN_081154f0");

int ATCmd_VTSSet(struct ATCtx *at, void *args)
{
    char dtmf[52];
    unsigned int len;
    unsigned int i;
    int rc;

    rc = AT_ParamString(args, 0, dtmf, 51, &len);
    if (rc == 0) {
        for (i = 0; i < len; i++) {
            char c = dtmf[i];
            if ((unsigned char)(c - '0') > 9 && c != '*' && c != '#')
                break;
        }
        if (i < len)
            rc = 6;
        else if (GRemoteCtrl_SendCmd(at->grc, 13, dtmf, len + 1) == 0)
            rc = 2;
    }
    return AT_Result(at, rc);
}
