/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_l2Disconnect(unsigned short cid) __asm__("FUN_08227f88");
void bt_muxFree(unsigned char m) __asm__("FUN_081f7cc4");

void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");

void bt_muxClose(unsigned char m)
{
    if (bt_l2Disconnect(bt_glob.mux[m].cid) != 2)
        bt_muxFree(m);
}
