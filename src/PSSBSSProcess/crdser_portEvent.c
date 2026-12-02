/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

struct crdser_tmo {
    struct crdser_intv intv;
    unsigned short attempt;
    unsigned short timeout;
};

struct crdser_pev {
    int code;
    int a;
    int b;
};

int btport_getInfo(struct btport *p, void **out) __asm__("FUN_0820ba80");
void crdser_linkEvent(struct obex_link *l, unsigned char ev, int arg) __asm__("FUN_08212148");
int obex_linkAdd(struct obex_link *l, void (*cb)(struct obex_link *l, unsigned char ev, int arg)) __asm__("FUN_081e7adc");
int obex_linkRemove(struct obex_link *l) __asm__("FUN_081e7bb8");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int bt_linkDrop(void *l) __asm__("FUN_081e7d00");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int obex_linkStart(struct obex_link *l, int keep) __asm__("FUN_081e7fbc");
int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms) __asm__("FUN_081e8094");
int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

static void crdser_up(struct crdser *const s)
{
    struct obex_link *l;
    unsigned char *dev;
    struct crdser_tmo sn;
    unsigned char m;
    int bad;

    *(long long *)&sn = 0;
    dev = (unsigned char *)s->dev + 60;
    sn.attempt = s->sniff.attempt;
    sn.intv.max = s->sniff.intv.max;
    sn.intv.min = s->sniff.intv.min;
    sn.timeout = s->sniff.timeout;
    bad = 0;
    m = 0;
    switch (s->sniff.mode) {
    case 0:
        m = 0;
        break;
    case 1:
        m = 1;
        break;
    case 2:
        m = 2;
        break;
    case 3:
        m = 3;
        break;
    default:
        bad = 1;
        break;
    }
    if (bad == 0) {
        l = &s->link;
        if (obex_linkAdd(l, crdser_linkEvent) != 18) {
            if (obex_linkOpen(l, dev) == 0) {
                if (obex_linkStart(l, 0) == 0) {
                    if (obex_linkSetTimeout(l, &sn, crdser_cfg.f0c) == 0
                        && obex_linkSetF5d(l, m) == 0)
                        return;
                    obex_linkClose(l);
                    bt_linkDrop(l);
                } else
                    obex_linkClose(l);
            }
            obex_linkRemove(l);
        }
    }
}

int crdser_portEvent(void *e, void *c)
{
    struct crdser_pev *ev = e;
    struct crdser *s = c;
    struct obex_link *l;
    struct btport_uev uev;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 1:
        uev.code = 1;
        uev.a = ev->a;
        break;
    case 2:
        if (btport_getInfo(s->port, (void **)&s->dev) == 0) {
            crdser_up(s);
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
        uev.a = ev->a;
        break;
    case 5:
        l = &s->link;
        bt_linkDrop(l);
        obex_linkClose(l);
        obex_linkRemove(l);
        s->dev = 0;
        uev.code = 5;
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
