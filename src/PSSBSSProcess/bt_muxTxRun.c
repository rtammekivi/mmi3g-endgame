/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_muxTxNext(unsigned char m) __asm__("FUN_081f76a4");

void bt_muxTxRun(unsigned char m) __asm__("FUN_081f7830");

void bt_muxTxRun(unsigned char m)
{
    int ok = (bt_glob.mux[m].flags & 0x80) ? 1 : (bt_glob.mux[m].flags & 4) ? 0 : 1;

    if (!ok)
        return;
    if (!(bt_glob.mux[m].flags & 8)) {
        bt_glob.mux[m].flags |= 8;
        bt_glob.mux[m].f104 = (bt_glob.mux + m)->dlcList.next;
    }
    while (bt_glob.mux[m].f13c <= 1 && (bt_glob.mux[m].flags & 8))
        bt_muxTxNext(m);
}



