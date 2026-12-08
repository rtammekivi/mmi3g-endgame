/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btraw.h"

struct btraw_sev {
    unsigned char code;
    unsigned char reason;
    struct btraw *c;
    union {
        int link;
        struct btraw_frame *f;
    } u;
    unsigned char status;
};

struct btraw *btraw_frameOwner(struct btraw_frame *f) __asm__("FUN_082105f8");
int btraw_rfSend(struct btraw_frame *f, int a) __asm__("FUN_081f86f8");

void btraw_event(void *e)
{
    struct btraw_sev *ev = e;
    struct btraw *c = ev->c;
    struct btraw_frame *f;
    struct btraw_ev uev;
    unsigned char *p;
    int n;
    int t;

    switch (ev->code) {
    case 7:
        switch (ev->reason) {
        case 0:
            c->state = 2;
            uev.code = 1;
            break;
        case 4:
            c->state = 0;
            uev.a = 4;
            uev.code = 2;
            c->buf = 0;
            break;
        default:
            c->state = 0;
            uev.code = 2;
            uev.a = 0;
            c->buf = 0;
            break;
        }
        btraw_notify(c, &uev);
        break;
    case 6:
        if (ev->status == 0) {
            uev.code = 3;
            c->state = 0;
            c->buf = 0;
            btraw_notify(c, &uev);
            if (ev->u.link == c->link)
                c->link = 0;
        }
        break;
    case 50:
        c = btraw_frameOwner(ev->u.f);
        if (c == 0)
            return;
        f = ev->u.f;
        switch ((unsigned int)c->f24) {
        case 2:
            p = f->resp + 2;
            t = *p++ << 8;
            n = (signed char)*p++;
            n = (t | (unsigned char)n) << 2;
            uev.a = (int)p;
            {
                register int k __asm__("r2") = 6;
                uev.code = k;
            }
            uev.b = n;
            n += 4;
            btraw_notify(c, &uev);
            n = (unsigned short)n;
            f->cur = f->resp + n;
            f->cnt = *f->cur + 1;
            if (*f->cur != 0) {
                if (btraw_rfSend(f, 1) == 2)
                    return;
                uev.code = 5;
                uev.a = c->f24;
                btraw_freeBuf(c);
                btraw_notify(c, &uev);
            } else {
                uev.code = 4;
                uev.a = c->f24;
                btraw_freeBuf(c);
                btraw_notify(c, &uev);
            }
            break;
        case 4:
        case 6:
            p = f->resp;
            t = p[0] << 8;
            n = (signed char)p[1];
            n = t | (unsigned char)n;
            uev.a = (int)(p + 2);
            uev.code = 6;
            uev.b = n;
            n += 2;
            btraw_notify(c, &uev);
            n = (unsigned short)n;
            f->cur = f->resp + n;
            f->cnt = *f->cur + 1;
            if (*f->cur != 0) {
                if (btraw_rfSend(f, 1) == 2)
                    return;
                uev.code = 5;
                uev.a = c->f24;
                btraw_freeBuf(c);
                btraw_notify(c, &uev);
            } else {
                uev.code = 4;
                uev.a = c->f24;
                btraw_freeBuf(c);
                btraw_notify(c, &uev);
            }
            break;
        }
        break;
    case 51:
        c = btraw_frameOwner(ev->u.f);
        if (c == 0)
            return;
        uev.code = 5;
        uev.a = c->f24;
        btraw_freeBuf(c);
        btraw_notify(c, &uev);
        break;
    case 52:
        c = btraw_frameOwner(ev->u.f);
        if (c == 0)
            return;
        uev.code = 5;
        uev.a = c->f24;
        btraw_freeBuf(c);
        btraw_notify(c, &uev);
        break;
    }
}
