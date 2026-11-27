/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciCmd0(void) __asm__("FUN_081ebe98");

void bt_hciCmd0(void)
{
    if (bt_glob.hciState <= 1 && bt_glob.cmd[0].op == 0) {
        bt_glob.cmd[0].op = 25;
        dl_insertTail(&bt_glob.hq[1], &bt_glob.cmd[0].dl);
        bt_hciKick();
    }
}
