/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

void *smlc_ItemCreate(struct dl *n) __asm__("FUN_080d8f44");
int smlc_ItemSend(void *item, int flush) __asm__("FUN_080d94b4");
void smlc_ItemFree(void *item) __asm__("FUN_080d91e8");

int smlc_SendItems(void) __asm__("FUN_080c4c98");

int smlc_SendItems(void)
{
    int ret;

    if (smlc.flags & 32 || smlc.mode & 8 || smlc.state == 14)
        return 0;
    do {
        void *cur = smlc.item;

        if (cur == 0) {
            if (smlc.next == 0)
                smlc.next = smlc.items.next;
            if (smlc.next == &smlc.items) {
                smlc.next = cur;
                return 0;
            }
            if ((smlc.item = smlc_ItemCreate(smlc.next)) == 0)
                return 12;
            smlc.next = smlc.next->next;
        }
        ret = smlc_ItemSend(smlc.item, 0);
        if (ret == 0 || ret == 2)
            smlc.item = 0;
        else if (cur == smlc.item) {
            smlc_ItemFree(cur);
            smlc.item = 0;
        }
    } while (ret == 0);
    return ret;
}
