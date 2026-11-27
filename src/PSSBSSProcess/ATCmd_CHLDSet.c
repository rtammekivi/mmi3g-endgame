/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "gremotectrl.h"

struct ATCtx {
    char pad0[12];
    struct GRemoteCtrl *grc;
};

int AT_ParamInt(void *args, int idx, unsigned int *out) __asm__("FUN_0815852c");
void AT_Error(struct ATCtx *at, unsigned int code) __asm__("FUN_08114bf8");
int GRemoteCtrl_SendCmd(struct GRemoteCtrl *grc, unsigned int cmd, const void *data, int len) __asm__("FUN_081074e4");
int ATCmd_CHLDSet(struct ATCtx *at, void *args) __asm__("FUN_081150d0");

int ATCmd_CHLDSet(struct ATCtx *at, void *args)
{
    unsigned int n;
    int ret = 1;

    if (AT_ParamInt(args, 0, &n) != 0)
        n = 9999;
    switch (n) {
    case 0:
        if (GRemoteCtrl_SendCmd(at->grc, 11, 0, 0) == 0)
            AT_Error(at, 100);
        else
            ret = 0;
        break;
    case 1:
        if ((at->grc->data.fd44 & 1) && (at->grc->data.fd44 & 32)) {
            if (GRemoteCtrl_SendCmd(at->grc, 26, 0, 0) == 0)
                AT_Error(at, 100);
            else
                ret = 0;
        } else if ((at->grc->data.fd44 & 1) && (at->grc->data.fd44 & 2)) {
            if (GRemoteCtrl_SendCmd(at->grc, 25, 0, 0) == 0)
                AT_Error(at, 100);
            else
                ret = 0;
        } else
            AT_Error(at, 3);
        break;
    case 2:
        if ((at->grc->data.fd44 & 1) && (at->grc->data.fd44 & 2)) {
            if (GRemoteCtrl_SendCmd(at->grc, 24, 0, 0) == 0)
                AT_Error(at, 100);
            else
                ret = 0;
        } else if ((at->grc->data.fd44 & 1) && (at->grc->data.fd44 & 32)) {
            if (GRemoteCtrl_SendCmd(at->grc, 24, 0, 0) == 0)
                AT_Error(at, 100);
            else
                ret = 0;
        } else if (at->grc->data.fd44 & 1) {
            if (GRemoteCtrl_SendCmd(at->grc, 29, 0, 0) == 0)
                AT_Error(at, 100);
            else
                ret = 0;
        } else if (at->grc->data.fd44 & 2) {
            if (GRemoteCtrl_SendCmd(at->grc, 28, 0, 0) == 0)
                AT_Error(at, 100);
            else
                ret = 0;
        } else
            AT_Error(at, 3);
        break;
    case 3:
        if (GRemoteCtrl_SendCmd(at->grc, 27, 0, 0) == 0)
            AT_Error(at, 100);
        else
            ret = 0;
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        n -= 10;
        if (GRemoteCtrl_SendCmd(at->grc, 12, &n, 1) == 0)
            AT_Error(at, 100);
        else
            ret = 0;
        break;
    default:
        AT_Error(at, 4);
        break;
    }
    return ret;
}
