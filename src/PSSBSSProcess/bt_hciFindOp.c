/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_hciPend {
    struct dl dl;
    char pad8[0x18];
    unsigned short op;
    char pad22[6];
    unsigned char ev;
};

struct dl *bt_hciFindOp(unsigned char ev, unsigned char *p) __asm__("FUN_081ec354");

struct dl *bt_hciFindOp(unsigned char ev, unsigned char *p)
{
    unsigned short op;
    struct dl *e;

    switch (ev) {
    case 14:
        op = le16_get(p + 1);
        break;
    case 15:
        op = le16_get(p + 2);
        break;
    default:
        op = 0;
    }
    for (e = bt_glob.hq[3].next; e != &bt_glob.hq[3]; e = e->next)
        if (((struct bt_hciPend *)e)->ev == ev && (op == 0 || ((struct bt_hciPend *)e)->op == op))
            return e;
    return 0;
}
