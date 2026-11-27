/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

extern unsigned char btvnd_cmd[] __asm__("d_083d3628");
extern unsigned char btvnd_baudSel __asm__("d_083d3633");

int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
int btvnd_setBaud4(unsigned short baud) __asm__("FUN_082133f4");

int btvnd_setBaud4(unsigned short baud)
{
    int ret = 2;

    switch (baud) {
    case 18432:
        btvnd_baudSel = 13;
        break;
    case 9216:
        btvnd_baudSel = 12;
        break;
    case 4608:
        btvnd_baudSel = 11;
        break;
    case 2304:
        btvnd_baudSel = 10;
        break;
    case 115:
        btvnd_baudSel = 9;
        break;
    case 57:
        btvnd_baudSel = 8;
        break;
    case 38:
        btvnd_baudSel = 7;
        break;
    case 19:
        btvnd_baudSel = 5;
        break;
    case 9:
        btvnd_baudSel = 3;
        break;
    default:
        ret = 1;
        break;
    }
    if (ret == 2)
        bt_coreQueue(0xfd01, 1, btvnd_cmd, 1);
    return ret;
}
