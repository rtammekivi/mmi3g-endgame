/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_linkConnect(struct btser *s) __asm__("FUN_0820bfc0");

int btser_linkConnect(struct btser *s)
{
    int ret = 0;

    if (s == 0)
        return 3;
    switch (obex_linkConnect(&s->link)) {
    case 2:
    case 19:
        break;
    case 12:
        ret = 5;
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}
