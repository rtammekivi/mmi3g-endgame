/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciKick(void) __asm__("FUN_081ebc34");

void bt_hciCmd1(void) __asm__("FUN_081ebee8");

void bt_hciCmd1(void)
{
    if (bt_glob.hciState <= 1 && bt_glob.cmd[1].op == 0) {
        bt_glob.cmd[1].op = 18;
        dl_insertTail(&bt_glob.hq[1], &bt_glob.cmd[1].dl);
        bt_hciKick();
    }
}
