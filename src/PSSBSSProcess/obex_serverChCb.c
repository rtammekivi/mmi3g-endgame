/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexevt.h"

extern unsigned char obex_srvOp __asm__("d_083d5445");
extern void (*const obex_srvStateTab[])(struct obex *o, unsigned char ev) __asm__("d_08386cdc");

unsigned int obex_chConnId(struct obex_ch *c) __asm__("FUN_081ea03e");
void obex_chClose(struct obex_ch *c) __asm__("FUN_081e426e");
void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");
int obex_notify(struct obex *o, unsigned char ev) __asm__("FUN_081e52f4");
void obex_serverTick(struct obex *o) __asm__("FUN_081e5008");

void obex_serverChCb(struct obex *o, unsigned char ev) __asm__("FUN_081e53f8");

void obex_serverChCb(struct obex *s, unsigned char ev)
{
    unsigned char op;
    unsigned char id;
    unsigned char c;
    int fail;
    int cur;
    struct obex *o = s;

    obex_evt.srv = o;
    op = o->ch.f22 & 0x7f;
    obex_srvOp = op;
    if (op == 2 || op == 3)
        o->f234 = op;
    switch (ev) {
    case 6:
        o->f228 = 0;
        if (o->f238 == 1) {
            o->f238 = 0;
            s->f124 = 0;
            if (o->f235 == 0xa0 && (o->ch.f22 & 0x7f) != 0x7f) {
                obex_btState = 3;
                o->f230(&obex_btState);
            } else {
                if (obex_srvOp == 0x7f && o->f234 != 0)
                    obex_srvOp = o->f234;
                obex_btState = 4;
                o->f230(&obex_btState);
            }
        }
        o->f294 = -1;
        o->f234 = 0;
        return;
    case 3:
        o->f236 = 0;
        o->f241 = 0;
        switch ((unsigned char)(o->ch.f22 & 0x7f)) {
        case 0:
        case 1:
        case 5:
            if (o->f23c == 0)
                o->f235 = 0xa0;
            o->f22c = 1;
            break;
        case 0x7f:
            if (o->f22c != 0)
                obex_serverReset(o);
            o->f22c = 1;
            break;
        case 2:
            o->f22c = 2;
            break;
        case 3:
            o->f22c = 3;
            break;
        default:
            o->f235 = 0xd1;
            o->f22c = 0;
            break;
        }
        break;
    case 5:
        o->f228 = s->f124 = 0;
        if (o->f238 == 1) {
            o->f238 = 0;
            if (obex_srvOp == 0x7f && o->f234 != 0)
                obex_srvOp = o->f234;
            obex_btState = 4;
            o->f230(&obex_btState);
        }
        obex_serverReset(o);
        o->f234 = 0;
        o->f240 = 0;
        o->f294 = -1;
        obex_btState = 2;
        o->f230(&obex_btState);
        break;
    case 1:
        if (o->f22c == 0)
            return;
        c = o->ch.f23;
        if ((((c & 0xc0) == 0xc0) | ((c & 0xc0) == 0x80)) == 0)
            break;
        if (c != 0xcb)
            goto ok;
        {
            cur = o->f294;
            if (cur != -1) {
                if (o->f294 == (unsigned char)obex_chConnId(&o->ch))
                    fail = 0;
                else {
                    obex_serverReset(o);
                    obex_chClose(&o->ch);
                    fail = 1;
                }
            } else {
                id = obex_chConnId(&o->ch);
                o->f294 = id;
                if (id != 0 || (&o->f298)[id] == 0) {
                    obex_serverReset(o);
                    o->f294 = cur;
                    o->f235 = 0xd3;
                    fail = 1;
                } else {
                    ((struct obex_req *)(&o->f298)[id])->f8 = id;
                ok:
                    fail = 0;
                }
            }
        }
        if (!fail)
            obex_notify(o, 5);
        return;
    }
    obex_notify(o, 0);
    if (o->f22c != 0)
        obex_srvStateTab[o->f22c](o, ev);
    else
        o->f236 = 0;
    if (ev == 4) {
        o->f240++;
        if ((o->ch.f22 & 0x7f) == 0x7f)
            o->f235 = 0xa0;
        if (o->f238 != 0) {
            obex_btState = 15;
            o->f230(&obex_btState);
        } else
            obex_serverTick(o);
    }
}
