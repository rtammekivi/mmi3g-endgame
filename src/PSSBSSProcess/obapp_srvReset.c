/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

void obapp_srvReset(struct obapp_ent1 *e, unsigned char mode) __asm__("FUN_08223f4c");

void obapp_srvReset(struct obapp_ent1 *e, unsigned char mode)
{
    bt_memset(&e->state, 0, 0x380);
    if (mode == 7)
        e->state = 1;
    else
        e->state = 0;
    e->active = mode;
    e->f620 &= 0xf9;
}
