/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

struct obex_csdp {
    unsigned char f0[0x2a];
    unsigned short state;
    unsigned short f2c;
    unsigned char f2e;
    unsigned char f2f;
    int type;
    unsigned short len;
    unsigned char f36[2];
    unsigned char *val;
};

struct obex_cev {
    unsigned char code;
    unsigned char status;
    char pad2[2];
    void *p4;
    struct obex_csdp *sdp;
};

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
int obex_clientSetMode(struct obex_creg *c, unsigned char mode) __asm__("FUN_081e6848");
int obex_clientRelease(struct obex_creg *c) __asm__("FUN_081e6870");
int sdp_parse(struct obex_csdp *s) __asm__("FUN_081f7f48");
int bt_chAccept(void *link, unsigned char srv, void *ch, unsigned char n) __asm__("FUN_081f3ca8");
void obex_disconnected(struct obex *o, unsigned char reason) __asm__("FUN_081e6208");

void obex_clientEvent(struct obex_cev *ev) __asm__("FUN_081e6a1c");

static inline void obex_clientFail(struct obex_creg *c)
{
    c->r.state = 1;
    obex_clientRelease(c);
}

static inline int obex_clientSdp(struct obex_creg *c, struct obex_csdp *s)
{
    int r = 1;

    s->state = 4;
    s->f2c = 3;
    while (c->nch <= 1) {
        r = sdp_parse(s);
        if (r == 0) {
            if (s->type == 1 && s->len == 1 && c->nch <= 1)
                c->chan[c->nch++] = *s->val;
            s->f2e = 1;
        } else if (r == 24) {
            s->f2e = 2;
            return r;
        } else
            break;
    }
    s->f2e = 0;
    if (c->nch != 0) {
        c->nch = 0;
        return 0;
    }
    return r;
}

void obex_clientEvent(struct obex_cev *ev)
{
    struct obex_creg *c;
    struct obex_csdp *s;
    int ret = 1;

    obex_lock();
    switch (ev->code) {
    case 101:
        obex_regPublish((char *)ev->p4 + 16);
        break;
    case 100:
        c = (struct obex_creg *)((char *)ev->p4 - 0xb8);
        c->r.f1d = ret;
        break;
    case 103:
        c = (struct obex_creg *)((char *)ev->p4 - 0xb8);
        c->r.f1d = ret;
        break;
    case 104:
        c = (struct obex_creg *)((char *)ev->p4 - 0xb8);
        c->r.f1d = ret;
        break;
    case 7:
        c = (struct obex_creg *)((char *)ev->p4 - 0xb8);
        if (ev->status == 0) {
            if (c->r.state != 3 || obex_clientSetMode(c, 0) != 2)
                goto release;
            c->r.state = 4;
        } else {
            c->fb4 = 0;
            if (c->r.state != 1) {
                c->r.state = ret;
                obex_disconnected(c->r.f98, 0);
            }
        }
        break;
    case 50:
        c = (struct obex_creg *)((char *)ev->sdp - 0xc8);
        if (c->r.state != 4)
            break;
        ret = obex_clientSdp(c, ev->sdp);
        if (ret == 0) {
            c->r.state = 5;
            for (c->cur = 0; c->cur <= 1; c->cur++) {
                ret = bt_chAccept((void *)c->fb4, c->chan[c->cur], c->r.f4, 4);
                if (ret == 2) {
                    c->cur++;
                    break;
                }
            }
            if (ret != 2)
                goto release;
            break;
        }
        if (ret == 24) {
            if (obex_clientSetMode(c, 1) == 2)
                break;
            obex_clientFail(c);
            break;
        }
        goto closed;
    release:
        obex_clientRelease(c);
        break;
    case 51:
    case 52:
    closed:
        s = ev->sdp;
        c = (struct obex_creg *)((char *)s - 0xc8);
        c->r.state = 1;
        obex_clientRelease(c);
        obex_disconnected(c->r.f98, 2);
        break;
    }
    obex_unlock();
}
