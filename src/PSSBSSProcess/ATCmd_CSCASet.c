/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

struct ATCmd_Csca {
    unsigned int type;
    char number[84];
};

int AT_ParamString(void *args, int idx, char *buf, int len, unsigned int *outlen) __asm__("FUN_08158330");
void AT_HexDecode(char *s) __asm__("FUN_08114c74");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int ATCmd_CSCASet(struct ATCtx *at, void *args) __asm__("FUN_08116d38");

int ATCmd_CSCASet(struct ATCtx *at, void *args)
{
    struct ATCmd_Csca csca;
    char buf[164];
    unsigned int len;
    int err = 1;

    if (AT_ParamString(args, 0, buf, 161, &len) == 0) {
        AT_HexDecode(buf);
        StarRec_PAL_strcpy(csca.number, buf);
        if (AT_ParamInt(args, 1, &csca.type) == 0)
            err = GRemoteCtrl_SendCmd(at->grc, 57, &csca, 88) == 0;
    }
    if (err)
        AT_Error(at, 100);
    return err;
}
