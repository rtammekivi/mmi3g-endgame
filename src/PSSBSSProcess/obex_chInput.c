/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
void obex_chClose(struct obex_ch *c) __asm__("FUN_081e426e");

void obex_chInput(struct obex *o, unsigned char *data, unsigned short len) __asm__("FUN_081e4298");

void obex_chInput(struct obex *o, unsigned char *data, unsigned short len)
{
    struct obex_ch *c = &o->ch;
    unsigned short n;
    unsigned char i;
    unsigned char op;
    char f;
    unsigned char k;
    unsigned char b;
    unsigned short l;

    if (c->f24 == 0)
        return;
    c->f4 = (int)data;
    c->f8 = len;
    while (c->f8 != 0) {
        n = (unsigned short)(c->f25 - c->f26) < c->f8 ? c->f25 - c->f26 : c->f8;
        for (i = c->f26; n != 0; n--, i++) {
            b = *(*(unsigned char **)&c->f4)++;
            l = c->f8;
            (&c->f0)[i] = b;
            c->f8 = l - 1;
            c->f26++;
        }
        if (c->f26 != c->f25)
            continue;
        do {
        switch (c->f24) {
        case 1:
            c->f10 = bt_getBE16(&c->f0 + 1);
            if (c->flags & 2)
                c->f22 = c->f0;
            else
                c->f21 = c->f0;
            switch (op = c->f22 & 0x7f) {
            case 0:
                c->f25 = 4;
                c->f24 = 8;
                c->f12 = 7;
                continue;
            case 5:
                if (c->flags & 2) {
                    c->f25 = 2;
                    c->f12 = op;
                    c->f24 = 7;
                    goto next;
                }
            default:
                c->f12 = 3;
                goto hdr;
            }
        case 2:
        case 3:
            c->f10 = bt_getBE16(&c->f0 + 1);
            f = c->flags;
            c->f12 = 3;
            if (f & 2) {
                if ((c->f0 & 0x7f) != (c->f22 & 0x7f)) {
                    if ((c->f0 & 0x7f) != 0x7f || (unsigned)((c->f22 & 0x7f) - 2) > 1)
                        goto close;
                    c->f22 = c->f0;
                    if (c->f24 == 2)
                        c->flags |= 16;
                    goto hdr;
                }
                if (c->f24 != 3)
                    goto close;
                c->f22 = c->f0;
            } else
                c->f21 = c->f0;
            c->fa = 0;
            goto check;
        case 7:
            c->f29 = c->f0;
            goto hdr;
        case 8:
            c->f27 = c->f0;
            c->fe = bt_getBE16(&c->f0 + 2);
            if (c->fe <= 58)
                goto close;
            c->flags |= 4;
        hdr:
            c->fa = 0;
            c->cb(o, 3);
            if (c->f24 == 0)
                return;
            break;
        case 4:
            {
                unsigned char *need = &c->f25;
                c->f23 = c->f0;
                k = 1;
                switch (c->f0 & 0xc0) {
                case 0x00:
                case 0x40:
                    k = 2;
                    break;
                case 0xc0:
                    k = 4;
                    break;
                }
                *need = k;
            }
            c->f24 = 5;
            c->f12 += c->f25 + 1;
            goto next;
        case 5:
            if (c->f25 == 2)
            {
                c->fc = bt_getBE16(&c->f0) - 3;
                c->fa = c->fc;
            }
            c->f14 = 0;
            c->cb(o, 1);
            if (c->f24 == 0)
                return;
            if (c->f25 != 2 || c->fa == 0)
                break;
            c->f24 = 6;
            c->f25 = 0;
            if (c->f8 == 0)
                goto next;
        case 6:
            c->f14 = c->f8 < c->fa ? c->f8 : c->fa;
            c->fa -= c->f14;
            c->f12 += c->f14;
            c->cb(o, 2);
            if (c->f24 == 0)
                return;
            c->f8 -= c->f14;
            c->f4 += c->f14;
            break;
        default:
            goto next;
        }
    check:
        if (c->f12 == c->f10) {
            if (c->fa != 0)
                goto close;
            c->f24 = 2;
            c->f25 = 3;
            if (c->flags & 16)
                c->cb(o, 0);
            else
                c->cb(o, 4);
        } else if (c->fa == 0) {
            c->f24 = 4;
            c->f25 = 1;
        }
        } while (0);
    next:
        if (c->f12 > c->f10)
            goto close;
        c->f26 = 0;
    }
    return;
close:
    obex_chClose(c);
}
