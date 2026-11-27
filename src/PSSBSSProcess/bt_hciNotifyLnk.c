/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void bt_hciNotifyRegs(unsigned short mask) __asm__("FUN_081ec180");

void bt_hciNotifyLnk(void *l) __asm__("FUN_081ef6b0");

void bt_hciNotifyLnk(void *l)
{
    struct bt_glob *g = &bt_glob;
    unsigned char save[32];

    memcpy(save, &g->f30, 32);
    g->f30 = 99;
    g->req = l;
    bt_hciNotifyRegs(0xffff);
    memcpy(&g->f30, save, 32);
}
