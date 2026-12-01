/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

void obex_l2Event(const unsigned char *ev) __asm__("FUN_081e7508");
int bt_regAdd(void *r) __asm__("FUN_081efeb8");
int bt_regSetMask(void *r, unsigned short mask) __asm__("FUN_081eff24");
unsigned char bt_setF178(unsigned char v) __asm__("FUN_081f0824");
void obex_linkConfigure(void *r) __asm__("FUN_081e74dc");

int obex_linkInit(void) __asm__("FUN_081e7a44");

static inline void listInit(struct dl *h)
{
    h->next = h;
    h->prev = h;
}

int obex_linkInit(void)
{
    struct fn2 { void (*a)(const unsigned char *); void (*b)(const unsigned char *); };
    ((struct fn2 *)&obex_mgr)->b = 0;
    ((struct fn2 *)&obex_mgr)->a = 0;
    obex_mgr.f8 = obex_l2Event;
    obex_mgr.f18 = 0;
    bt_regAdd(&obex_mgr);
    bt_regSetMask(&obex_mgr, 0x2168);
    bt_setF178(2);
    listInit(&obex_mgr.links);
    obex_mgr.reqMode = 1;
    obex_mgr.mode = 1;
    obex_mgr.f42 = 0x60;
    obex_mgr.f40 = 7;
    obex_mgr.f44 = 1;
    obex_mgr.f46 = 8;
    obex_mgr.f1c = 0;
    obex_mgr.f38 = 8000;
    obex_mgr.f3c = 8000;
    obex_mgr.f30 = 0;
    obex_mgr.f54 = obex_linkConfigure;
    return 1;
}
