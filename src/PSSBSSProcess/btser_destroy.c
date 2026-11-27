/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_destroy(struct btser **pp) __asm__("FUN_0820c2cc");

int btser_destroy(struct btser **pp)
{
    int ret = 0;

    if (pp == 0)
        return 3;
    if ((*pp)->port != 0 && btport_destroy(&(*pp)->port, &btser_flag) != 0)
        ret = 5;
    if (btser_refs == 1) {
        if (bt_regRemove2(&btser_secReg) != 0 || sppch_sdpRemove(&btser_sdpRec) != 0)
            ret = 5;
        btser_flag = 0;
    }
    if ((*pp)->fa0 == 1)
        btser_refs--;
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return ret;
}
