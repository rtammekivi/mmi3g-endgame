/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamString(void *args, int idx, char *buf, int len, int *outlen) __asm__("FUN_08158330");
void AT_HexDecode(char *s) __asm__("FUN_08114c74");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int AT_Result(struct ATCtx *at, int rc) __asm__("FUN_08114cec");

int ATCmd_COPSSelect(struct ATCtx *at, void *args) __asm__("FUN_081158d8");

int ATCmd_COPSSelect(struct ATCtx *at, void *args)
{
    char oper[56];
    int len;
    int rc;

    rc = AT_ParamString(args, 0, oper, 52, &len);
    if (rc == 0) {
        AT_HexDecode(oper);
        if (GRemoteCtrl_SendCmd(at->grc, 35, oper, StarRec_PAL_strlen(oper)) == 0)
            rc = 2;
    }
    return AT_Result(at, rc);
}
