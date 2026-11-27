/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_ldevQuery {
    struct dl dl;
    void *f8;
    char fc[0x10];
    void *f1c;
    unsigned char state;
};

struct bt_ldevEv {
    unsigned char type;
    char pad1[3];
    struct bt_reg *reg;
    void *obj;
    char padc[0x14];
};

int FUN_081ef978(void **res, void *arg);

int bt_ldevQuery(struct bt_ldevQuery *q) __asm__("FUN_081efb00");

int bt_ldevQuery(struct bt_ldevQuery *q)
{
    struct bt_ldevEv ev;
    int r;

    if (q == 0 || q->f8 == 0)
        return 18;
    q->f1c = 0;
    r = FUN_081ef978(&q->f1c, q->fc);
    if (r != 0 && r != 13)
        return r;
    if (bt_ldevReg.reg) {
        q->state = 1;
        ev.type = 60;
        ev.reg = bt_ldevReg.reg;
        ev.obj = q;
        bt_ldevReg.reg->cb(&ev);
        q->state++;
    } else
        q->state = 3;
    if (q->state != 3)
        return 2;
    if (q->f1c)
        return 0;
    return 13;
}
