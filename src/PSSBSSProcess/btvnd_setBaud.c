/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

extern unsigned char btvnd_cmd[] __asm__("d_083d3628");
extern unsigned char btvnd_baudDiv[] __asm__("d_083d3633");

void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
int btvnd_setBaud(unsigned short baud) __asm__("FUN_08212d08");

int btvnd_setBaud(unsigned short baud)
{
    int ret = 2;

    switch (baud) {
    case 9216:
        be16_put(btvnd_baudDiv, 13);
        break;
    case 4608:
        be16_put(btvnd_baudDiv, 27);
        break;
    case 2304:
        be16_put(btvnd_baudDiv, 55);
        break;
    case 1152:
    case 115:
        be16_put(btvnd_baudDiv, 112);
        break;
    case 576:
    case 57:
        be16_put(btvnd_baudDiv, 225);
        break;
    case 384:
    case 38:
        be16_put(btvnd_baudDiv, 424);
        break;
    case 96:
    case 9:
        be16_put(btvnd_baudDiv, 936);
        break;
    default:
        ret = 1;
        break;
    }
    if (ret == 2)
        bt_coreQueue(0xfc06, 2, btvnd_cmd, 1);
    return ret;
}
