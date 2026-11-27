/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_dlcFind(unsigned char m, unsigned char dlci, unsigned char *pj) __asm__("FUN_081f740c");

int bt_dlcFind(unsigned char m, unsigned char dlci, unsigned char *pj)
{
    int ret = 1;
    unsigned int j;

    for (j = 0; j <= 15; j++) {
        if ((bt_glob.dlc[m][j].flags & 1) && ((struct bt_ch *)bt_glob.dlc[m][j].ch)->f53 == dlci) {
            *pj = j;
            ret = 0;
            break;
        }
    }
    if (ret == 1)
        *pj = 0xff;
    return ret;
}
