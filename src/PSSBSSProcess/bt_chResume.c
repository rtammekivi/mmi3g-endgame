/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_chValid(struct bt_ch *c) __asm__("FUN_081f6cce");
int bt_chOpenTest(struct bt_ch *c) __asm__("FUN_081f6cfc");
int bt_dlcDisc(unsigned char m, unsigned char j) __asm__("FUN_081f7468");

int bt_chResume(struct bt_ch *c) __asm__("FUN_081f3dbc");

int bt_chResume(struct bt_ch *c)
{
    int ret = 1;

    if (!bt_chValid(c))
        return 18;
    if (bt_glob.dlc[c->f51][c->f52].ch) {
        if (c->st == 2 || (bt_chOpenTest(c) && c->st == 1)) {
            bt_glob.mux[c->f51].flags &= ~0x40;
            ret = bt_dlcDisc(c->f51, c->f52);
        } else if (c->st == 4)
            ret = 19;
    }
    return ret;
}
