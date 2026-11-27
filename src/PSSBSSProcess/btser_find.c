/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

struct btser *btser_find(struct dl *head) __asm__("FUN_0820c1b4");

struct btser *btser_find(struct dl *head)
{
    struct btser *ret = 0;
    struct dl *n = head->next;

    while (n != head && ((struct btser *)n)->event != btser_event)
        n = n->next;
    if (n != head)
        ret = (struct btser *)n;
    return ret;
}
