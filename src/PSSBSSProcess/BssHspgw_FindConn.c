/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

int BssHspgw_FindConn(struct BssHspgwInst *inst, struct BssHspgwEntry *entry, int idx, struct BssHspgwConn **out)
    __asm__("FUN_081b7c48");

int BssHspgw_FindConn(struct BssHspgwInst *inst, struct BssHspgwEntry *entry, int idx, struct BssHspgwConn **out)
{
    int ret = 1;
    int id = 0;
    int cid = 0;
    int i;

    if (inst != 0) {
        BssHspgw_GetEntryId(inst, entry, &id);
        for (i = 0; i < inst->count; i++) {
            struct BssHspgwEntry *e = inst->conns[i].entry[idx];
            int used = inst->conns[i].used;

            if (used == 1 && e != 0) {
                BssHspgw_GetEntryId(inst, e, &cid);
                if (id == cid) {
                    *out = &inst->conns[i];
                    ret = 0;
                    break;
                }
            }
        }
    }
    return ret;
}
