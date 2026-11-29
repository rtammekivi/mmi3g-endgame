/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

char bt_coreHciReset(void) __asm__("FUN_081ea590");

int btvnd_start(void (*cb)())
{
    int r;

    btvnd_cb = cb;
    btvnd_state = 3;
    switch (getRadioType()) {
    case 4:
        return 1;
    case 15:
        btvnd_seq.step = 0;
        btvnd_seqLoad(&btvnd_seq);
        if (btvnd_seq.cfg->type != 2)
            return 1;
        if (btvnd_seq.cfg->nsteps == 0)
            return 0;
        btvnd_seq.cur = btvnd_seq.cfg->steps;
        bt_coreUp++;
        r = bt_coreHciReset();
        if (r == 2)
            btvnd_seq.step++;
        return r;
    case 1:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 2:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 3:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 5:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 6:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 7:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 8:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 9:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 10:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 11:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 12:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 13:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    case 14:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    default:
        btvnd_op = 0x0c03;
        return bt_coreHciReset();
    }
}
