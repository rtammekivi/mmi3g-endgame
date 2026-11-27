/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

int btpc_destroy(struct btpc **pp) __asm__("FUN_0820d954");

int btpc_destroy(struct btpc **pp)
{
    int ret = 0;

    if (pp == 0)
        return 3;
    switch ((*pp)->state) {
    case 3:
        if (btpc_lnkDrop(*pp, (*pp)->fa8) != 0)
            ret = 5;
        break;
    case 4:
        if (btpc_lnkRelease(*pp, (*pp)->fa8, 21, 0) != 0)
            ret = 5;
        break;
    }
    if ((*pp)->port != 0 && btport_destroy(&(*pp)->port, &btpc_flag) != 0)
        ret = 5;
    if (btpc_refs == 1) {
        if (sppch_sdpRemove(&btpc_sdpRec) != 0)
            ret = 5;
        btpc_flag = 0;
    }
    if ((*pp)->state == 1)
        btpc_refs--;
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return ret;
}
