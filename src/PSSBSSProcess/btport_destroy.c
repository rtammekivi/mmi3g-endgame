/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int bt_srvReg(struct bt_ch *c, unsigned char *srv) __asm__("FUN_081f38f4");
int btport_destroy(struct btport **pp, unsigned char *ch) __asm__("FUN_0820b7e8");

int btport_destroy(struct btport **pp, unsigned char *ch)
{
    int ret = 0;

    if (pp == 0)
        return 3;
    switch ((*pp)->state) {
    case 2:
        if (btport_lnkDrop(*pp, (*pp)->link) != 0)
            ret = 5;
        break;
    case 3:
    case 5:
        if (bt_chResume(&(*pp)->ch) != 2)
            ret = 5;
        if (btport_lnkRelease(*pp, (*pp)->link, 21, 0) != 0)
            ret = 5;
        break;
    }
    if ((*pp)->opened != 0)
        bt_srvReg(&(*pp)->ch, ch);
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return ret;
}
