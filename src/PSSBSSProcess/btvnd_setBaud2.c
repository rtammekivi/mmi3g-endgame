/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

extern unsigned char btvnd_cmd[] __asm__("d_083d3628");
extern unsigned char btvnd_baudSel __asm__("d_083d3633");

int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
int btvnd_setBaud2(unsigned short baud) __asm__("FUN_08213014");

int btvnd_setBaud2(unsigned short baud)
{
    int ret = 2;

    switch (baud) {
    case 4608:
        btvnd_baudSel = 0;
        break;
    case 2304:
        btvnd_baudSel = 1;
        break;
    case 1152:
    case 115:
        btvnd_baudSel = 2;
        break;
    case 576:
    case 57:
        btvnd_baudSel = 3;
        break;
    case 384:
    case 38:
        btvnd_baudSel = 18;
        break;
    case 96:
    case 9:
        btvnd_baudSel = 20;
        break;
    default:
        ret = 1;
        break;
    }
    if (ret == 2)
        bt_coreQueue(0xfc09, 1, btvnd_cmd, 1);
    return ret;
}
