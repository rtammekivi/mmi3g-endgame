/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

int crdser_destroy(struct crdser **pp) __asm__("FUN_082122d8");

int crdser_destroy(struct crdser **pp)
{
    int ret = 0;

    if (pp == 0)
        return 3;
    switch ((*pp)->fa0) {
    case 2:
        if (crdser_lnkDrop(*pp, (*pp)->dev) != 0)
            ret = 5;
        break;
    case 3:
        if (crdser_lnkRelease(*pp, (*pp)->dev, 21, 0) != 0)
            ret = 5;
        break;
    }
    if ((*pp)->port != 0 && btport_destroy(&(*pp)->port, &crdser_flag) != 0)
        ret = 5;
    if (crdser_refs == 1) {
        if (bt_regRemove2(&crdser_secReg) != 0 || sppch_sdpRemove(&crdser_sdpRec) != 0)
            ret = 5;
        crdser_flag = 0;
    }
    if ((*pp)->fa0 == 1)
        crdser_refs--;
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return ret;
}
