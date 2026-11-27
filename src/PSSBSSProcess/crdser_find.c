/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

struct crdser *crdser_find(struct dl *head) __asm__("FUN_082121c0");

struct crdser *crdser_find(struct dl *head)
{
    struct crdser *ret = 0;
    struct dl *n = head->next;

    while (n != head && ((struct crdser *)n)->event != crdser_event)
        n = n->next;
    if (n != head)
        ret = (struct crdser *)n;
    return ret;
}
