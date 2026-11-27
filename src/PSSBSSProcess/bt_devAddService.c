/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(int n, int size) __asm__("FUN_08046d14");

int bt_devAddService(const char *addr, const unsigned *svc) __asm__("FUN_081e0cd8");

int bt_devAddService(const char *addr, const unsigned *svc)
{
    unsigned *n = 0;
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
    for (i = 0; i < c->n1; i++)
        if (*(unsigned short *)&c->list1[i] == *(unsigned short *)svc)
            return 2;
    n = internStarRec_PAL_calloc(c->n1 + 1, 4);
    if (n == 0)
        return 4;
    if (c->list1)
        StarRec_PAL_memcpy(n, c->list1, c->n1 * 4);
    StarRec_PAL_memcpy(&n[c->n1], svc, 4);
    if (c->list1) {
        internStarRec_PAL_free(c->list1);
        c->list1 = 0;
    }
    c->list1 = n;
    c->n1++;
    return 0;
}
