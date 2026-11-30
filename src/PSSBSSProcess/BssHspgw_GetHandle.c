/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

extern const char key_handle[] __asm__("s_0836ed24");

int BssHspgw_GetHandle(struct BssHspgwInst *inst, void *gcf, int *out) __asm__("FUN_081b7d48");

int BssHspgw_GetHandle(struct BssHspgwInst *inst, void *gcf, int *out)
{
    int ret = 0;
    int *h = 0;

    if (GCFStruct_GetInteger(gcf, key_handle, &h) != 0 || *h <= 0 || *h > inst->count)
        ret = 1;
    else if (out != 0)
        *out = *h;
    return ret;
}
