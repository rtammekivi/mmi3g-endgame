/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_secEv {
    unsigned char code;
    unsigned char f1[7];
    struct bt_sec *sec;
};

void bt_l2chEvent(struct bt_l2ch *c, int ev) __asm__("FUN_08228bd8");
void bt_l2secCb(struct bt_secEv *e) __asm__("FUN_08228778");

void bt_l2secCb(struct bt_secEv *e)
{
    struct bt_l2ch *c = (struct bt_l2ch *)((char *)e->sec - 0x38);

    c->flags &= ~1;
    if (e->code == 0x28)
        bt_l2chEvent(c, 19);
    else if (e->code == 0x29)
        bt_l2chEvent(c, 20);
}
