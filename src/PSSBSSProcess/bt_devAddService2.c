/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");

int bt_devAddService2(const char *addr, const unsigned short *svc) __asm__("FUN_081e0e50");

int bt_devAddService2(const char *addr, const unsigned short *svc)
{
    unsigned short *n = 0;
    unsigned i;
    struct bt_device_entry *c;

    if (addr == 0)
        return 3;
    if (svc == 0)
        return 3;
    i = bt_devFind(addr);
    if (i >= 40)
        return 5;
    c = &bt_devs[i];
    for (i = 0; i < c->n2; i++)
        if (c->list2[i] == *svc)
            return 2;
    n = internStarRec_PAL_calloc(c->n2 + 1, 2);
    if (n == 0)
        return 4;
    if (c->list2)
        StarRec_PAL_memcpy(n, c->list2, c->n2 * 2);
    StarRec_PAL_memcpy(&n[c->n2], svc, 2);
    if (c->list2) {
        internStarRec_PAL_free(c->list2);
        c->list2 = 0;
    }
    c->list2 = n;
    c->n2++;
    return 0;
}
