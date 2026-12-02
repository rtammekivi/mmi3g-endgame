/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-skip-blocks */
#include "btstack.h"
#include "btch.h"

struct bt_ctlFrame {
    struct dl dl;
    char pad8[8];
    void *f10;
    char pad14[0x36 - 0x14];
    unsigned char addr;
};

struct bt_ctlFrame *dl_pop(struct dl *h) __asm__("FUN_081ea14a");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_muxXmit(unsigned char ctl, unsigned char m, struct bt_ctlFrame *f) __asm__("FUN_081f5704");

int bt_dlcSendFrame(unsigned char ctl, unsigned char m, unsigned char j) __asm__("FUN_081f5ea0");

int bt_dlcSendFrame(unsigned char ctl, unsigned char m, unsigned char j)
{
    struct dl *q = &bt_glob.mux[m].txFree;
    struct bt_ctlFrame *f;
    unsigned char dlci;
    int ret;

    if (q->next == q)
        return 12;
    f = dl_pop(q);
    dlci = 0;
    if (j != 255)
        dlci = ((struct bt_ch *)bt_glob.dlc[m][j].ch)->f53;
    if (bt_glob.mux[m].flags & 1)
        f->addr = dlci << 2 | 3;
    else
        f->addr = dlci << 2 | 1;
    f->f10 = 0;
    ret = bt_muxXmit(ctl, m, f);
    if (ret != 2)
        dl_append(&bt_glob.mux[m].txFree, &f->dl);
    return ret;
}
