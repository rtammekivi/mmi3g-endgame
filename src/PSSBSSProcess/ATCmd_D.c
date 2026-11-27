/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int ATCmd_D(struct ATCtx *at, void *args) __asm__("FUN_08114eec");

int ATCmd_D(struct ATCtx *at, void *args)
{
    char number[122];
    unsigned int len;
    int ret = 1;
    unsigned int n;

    StarRec_PAL_memset(number, 0, sizeof(number));
    switch ((unsigned int)AT_ParamString(args, 0, number, 41, &len)) {
    case 0:
        n = StarRec_PAL_strlen(number);
        if (n == 0)
            AT_Error(at, 0x101);
        else if (GRemoteCtrl_SendCmd(at->grc, 8, number, n + 1) == 0)
            AT_Error(at, 100);
        else
            ret = 0;
        break;
    case 6:
        AT_Error(at, 27);
        break;
    case 7:
        AT_Error(at, 26);
        break;
    default:
        AT_Error(at, 27);
        break;
    }
    return ret;
}
