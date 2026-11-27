/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");

int bt_devSetList(const char *addr, unsigned n, const unsigned *data) __asm__("FUN_081e0c34");

int bt_devSetList(const char *addr, unsigned n, const unsigned *data)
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
        if (bt_devs[i].list1) {
            internStarRec_PAL_free(bt_devs[i].list1);
            bt_devs[i].list1 = 0;
            bt_devs[i].n1 = 0;
        }
        bt_devs[i].list1 = internStarRec_PAL_calloc(n, 4);
        if (bt_devs[i].list1 == 0)
            ret = 4;
        else {
            StarRec_PAL_memcpy(bt_devs[i].list1, data, n * 4);
            bt_devs[i].n1 = n;
        }
    }
    return ret;
}
