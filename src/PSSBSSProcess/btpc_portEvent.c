/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

struct btpc_info {
    unsigned char f0[8];
    unsigned int tmo;
    unsigned char f5d;
};

struct btpc_pev {
    int code;
    int a;
    int b;
};

int btport_getInfo(struct btport *p, void **out) __asm__("FUN_0820ba80");
struct btpc_info *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
void btpc_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_0820d850");
int obex_linkAdd(struct obex_link *l, void (*cb)(struct obex_link *l, unsigned char ev, int arg)) __asm__("FUN_081e7adc");
int obex_linkRemove(struct obex_link *l) __asm__("FUN_081e7bb8");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int bt_linkDrop(void *l) __asm__("FUN_081e7d00");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int obex_linkStart(struct obex_link *l, int keep) __asm__("FUN_081e7fbc");
int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms) __asm__("FUN_081e8094");
int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");

int btpc_portEvent(void *e, void *c)
{
    struct btpc_pev *ev = e;
    struct btpc *s = c;
    struct obex_link *l;
    unsigned char *dev;
    struct btpc_info *info;
    struct btport_uev uev;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 1:
        uev.code = 1;
        uev.a = ev->a;
        break;
    case 2:
        if (btport_getInfo(s->port, (void **)&s->fa8) == 0) {
            dev = (unsigned char *)s->fa8 + 60;
            info = btmgr_getLocalInfo();
            l = &s->link;
            if (obex_linkAdd(l, btpc_linkEvent) != 18) {
                if (obex_linkOpen(l, dev) == 0) {
                    if (obex_linkStart(l, 0) == 0) {
                        if (obex_linkSetTimeout(l, info, info->tmo) == 0
                            && obex_linkSetF5d(l, info->f5d) == 0)
                            goto done;
                        obex_linkClose(l);
                        bt_linkDrop(l);
                    } else
                        obex_linkClose(l);
                }
                obex_linkRemove(l);
            }
        }
    done:
        uev.code = 2;
        uev.a = ev->b;
        break;
    case 3:
        uev.code = 3;
        break;
    case 4:
        uev.code = 4;
        break;
    case 5:
        l = &s->link;
        bt_linkDrop(l);
        obex_linkClose(l);
        obex_linkRemove(l);
        s->fa8 = 0;
        uev.code = 5;
        uev.a = 0;
        break;
    case 6:
        uev.code = 6;
        break;
    case 7:
        uev.code = 7;
        break;
    case 8:
        uev.code = 8;
        uev.a = ev->a;
        uev.b = ev->b;
        break;
    case 9:
        uev.code = 9;
        break;
    default:
        uev.code = 0;
        break;
    }
    return s->cb(&uev, s->ctx);
}
