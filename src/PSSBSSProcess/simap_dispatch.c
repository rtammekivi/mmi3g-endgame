/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"
#include "obexlink.h"

struct simap_q {
    char pad0[0x12e];
    unsigned char f12e;
    char pad12f[0x298 - 0x12f];
    int f298;
    char pad29c[0x3b4 - 0x29c];
    unsigned char f3b4;
};

struct simap_qEv {
    unsigned char type;
    int status;
    unsigned short f8;
    int value;
};

struct simap_uev {
    int code;
    char *addr;
    void *cb;
    int pad[3];
};

char *btmgr_getLocalInfo(void) __asm__("FUN_08201c34");
int obex_linkAdd(struct obex_link *l, void (*cb)(void)) __asm__("FUN_081e7adc");
void simap_nop(void) __asm__("FUN_08211248");
int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms) __asm__("FUN_081e8094");
int obex_linkSetF5d(struct obex_link *l, unsigned char v) __asm__("FUN_081e8168");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int obex_linkRemove(struct obex_link *l) __asm__("FUN_081e7bb8");
int simap_queueCancel(void *q) __asm__("FUN_08225cfc");
int bt_chMuxFlag(void *c) __asm__("FUN_081f42b0");
char *bt_addrToStr(const unsigned char *a, char *buf) __asm__("FUN_081e98cc");
void simap_event(void *p) __asm__("FUN_0821127c");
int simap_disconnect(struct simap *p) __asm__("FUN_0821129c");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int bt_chCredit(void *c, unsigned char n) __asm__("FUN_081f4234");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_0804927c");
void simap_dispatch(struct simap_q *q, struct simap_qEv *m) __asm__("FUN_08211884");

void simap_dispatch(struct simap_q *q, struct simap_qEv *m)
{
    struct simap *p = (struct simap *)((char *)q - 16);
    char save[12];
    struct simap_uev ev;
    char buf[20];
    struct obex_link *l;
    unsigned char *lk;
    char *info;

    switch (m->type) {
    case 2:
        if (m->status == 0) {
            lk = (unsigned char *)p->link + 60;
            l = (struct obex_link *)&p->pad29c[0x3d8 - 0x29c];
            info = btmgr_getLocalInfo();
            __asm__ volatile ("" : : "r" (l));
            __asm__ volatile ("" : : "r" (lk));
            if (obex_linkAdd(l, simap_nop) != 18) {
                if (obex_linkOpen(l, lk) != 0)
                    obex_linkRemove(l);
                else if (obex_linkSetTimeout(l, info, *(unsigned int *)(info + 8)) != 0
                         || obex_linkSetF5d(l, info[12]) != 0) {
                    obex_linkClose(l);
                    obex_linkRemove(l);
                }
            }
        }
        if (p->state == 5)
            simap_queueCancel(p->f10);
        else if (m->status == 0) {
            bt_chMuxFlag(p->ch);
            p->state = 6;
            ev.code = 35;
            ev.addr = bt_addrToStr(*(unsigned char **)&p->link + 60, buf);
            ev.cb = simap_appCb;
            simap_event(&ev);
            p->f474 = 1;
            simap_notify(p);
        } else {
            p->f474 = 2;
            p->f478 = 0;
            p->state = 5;
            simap_disconnect(p);
        }
        break;
    case 3:
        p->f474 = 3;
        p->f478 = 19;
        p->state = 5;
        break;
    case 4:
        if (m->status == 0) {
            struct obex_link *k = (struct obex_link *)&p->pad29c[0x3d8 - 0x29c];
            obex_linkClose(k);
            obex_linkRemove(k);
            switch (p->state) {
            case 4:
                p->state = 5;
                p->f474 = 2;
                p->f478 = 19;
                simap_disconnect(p);
                break;
            case 5:
                p->state = 5;
                ev.code = 36;
                ev.addr = bt_addrToStr(*(unsigned char **)&p->link + 60, buf);
                ev.cb = simap_appCb;
                simap_event(&ev);
                simap_disconnect(p);
                break;
            case 6:
                p->f474 = 3;
                p->f478 = 0;
                ev.code = 36;
                ev.addr = bt_addrToStr(*(unsigned char **)&p->link + 60, buf);
                ev.cb = simap_appCb;
                simap_event(&ev);
                p->state = 5;
                break;
            }
        } else if (m->status == 23) {
            p->f474 = 2;
            p->f478 = 0xfe;
            p->state = 5;
            simap_disconnect(p);
        }
        break;
    case 5:
        if (m->status == 0) {
            p->f474 = 6;
            p->f478 = m->value;
            p->f47c = m->f8;
            switch (simap_notify(p)) {
            case 0:
                StarRec_PAL_memset(&p->f474, 0, 12);
                p->f474 = 7;
                simap_notify(p);
                break;
            case 1:
                bt_chCredit(p->ch, 1);
                break;
            }
        }
        break;
    case 6: {
        register char *(*cpy)(char *d, const char *s) __asm__("r3") = StarRec_PAL_strcpy;

        q->f3b4 = 20;
        q->f298 = m->value;
        q->f12e = 0;
        cpy(save, (char *)&p->f474);
        if (m->status == 0)
            p->f474 = 4;
        else
            p->f474 = 5;
        simap_notify(p);
        cpy = StarRec_PAL_strcpy;
        cpy((char *)&p->f474, save);
    }
        break;
    }
}
