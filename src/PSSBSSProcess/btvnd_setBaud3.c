/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

extern unsigned char btvnd_cmd[] __asm__("d_083d3628");
extern unsigned char btvnd_baudDiv[] __asm__("d_083d3633");

void be16_put(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
int btvnd_setBaud3(unsigned short baud) __asm__("FUN_082131e0");

int btvnd_setBaud3(unsigned short baud)
{
    int ret = 2;

    switch (baud) {
    case 9216:
        be16_put(btvnd_baudDiv, 0x55ff);
        break;
    case 4608:
        be16_put(btvnd_baudDiv, 0x22fd);
        break;
    case 2304:
        be16_put(btvnd_baudDiv, 0x44fa);
        break;
    case 1152:
    case 115:
        be16_put(btvnd_baudDiv, 0xf3);
        break;
    case 576:
    case 57:
        be16_put(btvnd_baudDiv, 0xe6);
        break;
    case 384:
    case 38:
        be16_put(btvnd_baudDiv, 0x199);
        break;
    case 96:
    case 9:
        be16_put(btvnd_baudDiv, 0x2264);
        break;
    default:
        ret = 1;
        break;
    }
    if (ret == 2)
        bt_coreQueue(0xfc18, 2, btvnd_cmd, 1);
    return ret;
}
