/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");

int bt_chMuxFlag(struct bt_ch *c) __asm__("FUN_081f42b0");

int bt_chMuxFlag(struct bt_ch *c)
{
    int ret = 0;

    if (!bt_chValid(c))
        return 0;
    if (bt_chOpenTest(c))
        ret = (bt_glob.mux[c->f51].flags & 0x80) != 0;
    return ret;
}
