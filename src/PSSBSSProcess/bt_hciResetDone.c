/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciNotifyAll(void) __asm__("FUN_081ec30c");
void bt_hciInitSeq(unsigned char step) __asm__("FUN_081ed110");

void bt_hciResetDone(int *ev) __asm__("FUN_081ed2d4");

void bt_hciResetDone(int *ev)
{
    if (*ev == 1) {
        bt_glob.hciState = 0;
        bt_glob.f30 = 104;
    } else if (*ev == 22) {
        bt_glob.hciState = 2;
        bt_glob.f30 = 100;
    } else {
        bt_hciInitSeq(1);
        return;
    }
    bt_hciNotifyAll();
}
