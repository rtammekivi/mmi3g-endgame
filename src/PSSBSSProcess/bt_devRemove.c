/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memmove(void *d, const void *s, int n) __asm__("FUN_08049340");

unsigned history_remove_device(const char *addr);
int bt_devRemove(const char *addr) __asm__("FUN_081e16a8");

int bt_devRemove(const char *addr)
{
    int ret = 0;
    unsigned i;

    i = bt_devFind(addr);
    if (i == 40)
        ret = 5;
    else {
        if (bt_devs[i].list1) {
            internStarRec_PAL_free(bt_devs[i].list1);
            bt_devs[i].list1 = 0;
            bt_devs[i].n1 = 0;
        }
        if (bt_devs[i].list2) {
            internStarRec_PAL_free(bt_devs[i].list2);
            bt_devs[i].list2 = 0;
            bt_devs[i].n2 = 0;
        }
        history_remove_device(bt_devs[i].addr);
        bt_devCount--;
        if (i < bt_devCount)
            StarRec_PAL_memmove(&bt_devs[i], &bt_devs[i + 1], (bt_devCount - i) * sizeof(struct bt_device_entry));
        if (db_save() == 0)
            ret = 5;
        bt_devNotify((void *)i);
    }
    return ret;
}
