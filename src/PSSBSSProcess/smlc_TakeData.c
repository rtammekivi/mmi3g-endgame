/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

void internStarRec_PAL_free(void *p);

int smlc_TakeData(void **out) __asm__("FUN_080c46b8");

int smlc_TakeData(void **out)
{
    if (!(smlc.flags & 8))
        return 1;
    if (smlc.ev.type != 2)
        return 1;
    if (out != 0) {
        struct smlc_cred *b = smlc.rx;

        if (b != 0 && b->out != 0 && b->out != b->data)
            internStarRec_PAL_free(b->out);
        *out = smlc.rx;
        smlc.rx = 0;
    }
    smlc.ev.type = 0;
    smlc.flags &= ~8;
    smlc.mode &= 0x75;
    smlc_Notify(14, 200);
    return 0;
}
