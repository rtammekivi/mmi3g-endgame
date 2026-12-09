/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-thread-jumps */
#include "oppsrv.h"

struct oppsrv_oev {
    unsigned char code;
    unsigned char sub;
    char pad2[2];
    struct oppsrv *p;
    char pad8[4];
    unsigned char name[0x10c - 0xc];
    unsigned short nlen;
    char type[0x120 - 0x10e];
    int size;
};

struct oppsrv_peer {
    char pad0[2];
    unsigned char kind;
    char pad3[9];
    unsigned char *link;
};

void *internStarRec_PAL_malloc(unsigned int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int bt_utf16ToUtf8Buf(const unsigned char *in, unsigned int inlen, char *out, unsigned int len) __asm__("FUN_08212a3c");
int obapp_setTarget(struct oppsrv *p, void *target) __asm__("FUN_08223610");
int obapp_ctl(struct oppsrv *p, struct oppsrv_peer *arg) __asm__("FUN_082236dc");
char *bt_addr2str(const void *addr, void *buf) __asm__("FUN_081e98cc");

static inline void oppsrv_onConnect(struct oppsrv *p, unsigned char sub)
{
    switch (sub) {
    case 1:
        p->ev.code = 1;
        p->ev.a = p->name;
        break;
    case 2:
        break;
    case 3:
        p->st = 2;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        obex_srvRespond(p, 81);
        break;
    }
}

static inline void oppsrv_onPut(struct oppsrv *p, struct oppsrv_oev *ev)
{
    unsigned short n;
    unsigned int size;
    char *buf;
    const unsigned char *name;

    if (ev->sub != 3)
        return;
    name = ev->name;
    n = ev->nlen;
    size = (n >> 1) * 4 + 1;
    buf = internStarRec_PAL_malloc(size);
    if (buf != 0 && bt_utf16ToUtf8Buf(name, n, buf, size) != 0) {
        internStarRec_PAL_free(buf);
        buf = 0;
    }
    if (buf == 0) {
        obex_srvRespond(p, 80);
        return;
    }
    p->ev.code = 6;
    p->ev.a = buf;
    p->ev.b = (unsigned int)ev->type;
    p->f94 = ev->size;
    if (obapp_setTarget(p, p) == 0)
        oppsrv_notify(p);
    __asm__ volatile ("" : : "r" (buf));
    internStarRec_PAL_free(buf);
}

static inline void oppsrv_onClose(struct oppsrv *p)
{
    if (p->active != 0)
        p->state = 1;
    else
        p->state = 0;
    p->ev.code = 3;
    p->ev.a = p->name;
    oppsrv_notify(p);
}

void oppsrv_event(struct oppsrv_oev *ev)
{
    struct oppsrv *p = ev->p;
    struct oppsrv_peer peer;

    switch (ev->code) {
    case 1:
        oppsrv_onConnect(p, ev->sub);
        break;
    case 2:
        switch (p->state) {
        case 2:
            oppsrv_notify(p);
            break;
        case 3:
            switch (p->st) {
            case 1:
                p->st = 0;
                p->ev.code = 5;
                oppsrv_notify(p);
                break;
            case 2:
                obex_srvAccept(p);
                break;
            }
            break;
        }
        break;
    case 7:
        oppsrv_onPut(p, ev);
        break;
    case 8:
        obex_srvRespond(p, 81);
        break;
    case 9:
        switch (ev->sub) {
        case 1:
            p->state = 3;
            p->ev.code = 2;
            p->ev.a = p->name;
            oppsrv_notify(p);
            break;
        case 2:
            p->state = 2;
            p->ev.a = p->name;
            p->ev.code = 3;
            break;
        case 3:
            p->ev.code = 7;
            oppsrv_notify(p);
            break;
        }
        break;
    case 10:
        if (ev->sub == 3) {
            p->ev.code = 8;
            oppsrv_notify(p);
        }
        break;
    case 11:
        p->state = 2;
        if (obapp_ctl(p, &peer) != 0 && peer.kind == 4 && peer.link != 0)
            bt_addr2str(peer.link + 60, p->name);
        break;
    case 12:
        oppsrv_onClose(p);
        break;
    }
}
