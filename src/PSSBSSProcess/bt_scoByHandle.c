/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_sco *bt_scoByHandle(int h) __asm__("FUN_081f1f08");

struct bt_sco *bt_scoByHandle(int h)
{
    struct bt_sco *s = &bt_glob.sco1;

    h &= 0xfff;
    if (s->st && s->handle == h)
        return s;
    return 0;
}
