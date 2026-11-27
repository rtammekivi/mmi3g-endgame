/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");

int bt_devSetList2(const char *addr, unsigned n, const unsigned short *data) __asm__("FUN_081e0dac");

int bt_devSetList2(const char *addr, unsigned n, const unsigned short *data)
{
    int ret = 0;
    unsigned i;

    if (addr == 0)
        return 3;
    if (data == 0)
        return 3;
    i = bt_devFind(addr);
    if (i >= 40)
        ret = 5;
    else {
        if (bt_devs[i].list2) {
            internStarRec_PAL_free(bt_devs[i].list2);
            bt_devs[i].list2 = 0;
            bt_devs[i].n2 = 0;
        }
        bt_devs[i].list2 = internStarRec_PAL_calloc(n, 2);
        if (bt_devs[i].list2 == 0)
            ret = 4;
        else {
            StarRec_PAL_memcpy(bt_devs[i].list2, data, n * 2);
            bt_devs[i].n2 = n;
        }
    }
    return ret;
}
