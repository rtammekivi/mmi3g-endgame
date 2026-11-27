/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciCmd2(void) __asm__("FUN_081ebf38");

void bt_hciCmd2(void)
{
    if (bt_glob.hciState <= 1 && bt_glob.cmd[2].op == 0) {
        bt_glob.cmd[2].op = 35;
        dl_insertTail(&bt_glob.hq[1], &bt_glob.cmd[2].dl);
        bt_hciKick();
    }
}
