/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

int btcli_destroy(struct btcli **pp) __asm__("FUN_0820cc0c");

int btcli_destroy(struct btcli **pp)
{
    int ret = 0;

    if (pp == 0)
        return 3;
    if (*pp == 0)
        return 3;
    if ((*pp)->state != 0) {
        btcli_disconnect(*pp);
        (*pp)->cb = 0;
    } else {
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return ret;
}
