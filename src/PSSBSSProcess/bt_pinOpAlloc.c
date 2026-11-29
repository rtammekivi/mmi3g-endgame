/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_pinOp {
    struct dl dl;
    unsigned char busy;
    char pad9[0x27];
};

extern struct bt_pinOp bt_pinOps[7] __asm__("d_083d75c0");

struct bt_pinOp *bt_pinOpAlloc(void) __asm__("FUN_081f2b64");

struct bt_pinOp *bt_pinOpAlloc(void)
{
    unsigned int i = 0;
    unsigned int n = 6;
    unsigned int off = 0;

    for (; i <= n; i++, off += sizeof(struct bt_pinOp))
        if (bt_pinOps[i].busy == 0)
            return (struct bt_pinOp *)((char *)bt_pinOps + off);
    return 0;
}
