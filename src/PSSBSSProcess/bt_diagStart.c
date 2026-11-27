/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"


int bt_diagStart(int diag, int arg) __asm__("FUN_081d77b4");

int bt_diagStart(int diag, int arg)
{
    unsigned r;

    r = StarRec_PAL_BT_Query_Diag();
    switch (r) {
    case 0:
        return 7;
    case 1:
        return 0;
    case 2:
        if (bt_handlers.pad[0] == 0) {
            StarRec_PAL_BT_Set_Diag_init(diag);
            bt_handlers.pad[0] = r;
            return bt_start(arg);
        }
        return 8;
    }
    return 5;
}
