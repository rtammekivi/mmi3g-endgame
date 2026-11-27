/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_SmlNop(void) __asm__("FUN_080d7376");

int smlc_Close(void) __asm__("FUN_080c416c");

int smlc_Close(void)
{
    int ret = 0;

    if (smlc.state != 15) {
        if (smlc.state != 0)
            ret = 11;
    } else {
        if (smlc.locUri != 0) {
            internStarRec_PAL_free(smlc.locUri);
            smlc.locUri = 0;
        }
        if (smlc.tgtUri != 0) {
            internStarRec_PAL_free(smlc.tgtUri);
            smlc.tgtUri = 0;
        }
        if (smlc.devInf != 0) {
            internStarRec_PAL_free(smlc.devInf);
            smlc.devInf = 0;
        }
        if (smlc.flags & 0x4000) {
            ret = DataAccess_SmlNop();
            if (ret == 0)
                smlc.flags &= ~0x4000;
        }
    }
    if (ret == 0)
        smlc.state = 0;
    return ret;
}
