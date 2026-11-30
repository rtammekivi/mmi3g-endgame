/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

int BssHspgw_ConnAlloc(struct BssHspgwInst *inst, struct BssHspgwConn **out) __asm__("FUN_081b7b94");

int BssHspgw_ConnAlloc(struct BssHspgwInst *inst, struct BssHspgwConn **out)
{
    int ret = 0;
    int i = 0;
    unsigned int k;

    if (inst == 0 || out == 0)
        return ret;
    while (inst->count > i + 1 && inst->conns[i].used != 0)
        i++;
    if (inst->conns[i].used == 0) {
        *out = &inst->conns[i];
        ret = (*out)->id;
        BssHspgw_ConnReset(*out);
        (*out)->used = 1;
        (*out)->connected = 0;
        (*out)->f3c = 0;
        for (k = 0; k < 8; k++)
            (*out)->entry[k] = 0;
        MsgQueue_Reset((*out)->queue);
    } else {
        *out = 0;
        ret = 0;
    }
    return ret;
}
