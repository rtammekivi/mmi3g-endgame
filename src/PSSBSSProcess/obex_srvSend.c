/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_lowerReady(struct obex_lower *l) __asm__("FUN_081e5ed0");
int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a64");

int obex_srvSend(struct obex *o, int body, int final) __asm__("FUN_081e33e4");

int obex_srvSend(struct obex *o, int body, int final)
{
    int ret;
    int st;
    unsigned short n;
    int kind;
    unsigned char *mode;
    unsigned short *p;
    int v;
    int len;

    obex_lock();
    __asm__ volatile ("" : : "r" (body));
    if (o == 0 || obex_valid(o) == 0) {
        ret = 18;
        goto out;
    }
    n = o->f124;
    mode = &o->f2a4;
    ret = 11;
    if (*mode != 0)
        goto out;
    o->f124 = 0;
    ret = 4;
    if (obex_lowerReady(o->ch.lower) == 0)
        goto out;
    st = 2;
    ret = 31;
    if (n > obex_chLimit(&o->ch, 2))
        goto out;
    ret = 30;
    if (body == 0)
        goto out;
    o->f124 = 0;
    o->f29c = o->f8->f8(body);
    o->f2a0 = n;
    o->f2a2 = 0;
    o->f2ac = 0x20;
    o->f298 = body;
    *mode = st;
    o->f2ad = st;
    o->f2b0 = final;
    kind = 1;
    obex_chReset(&o->ch);
    if (o->f2a0 == 0) {
        kind = 2;
        p = &o->f2a0;
        if (o->f29c + 3U < obex_chLimit(&o->ch, 2)) {
            len = o->f29c;
            __asm__ volatile ("" : : "r" (len));
            v = len + 3;
        } else
            v = obex_chLimit(&o->ch, 2);
        *p = v;
        if (o->f29c == -1)
            o->f2a0 = 0;
    }
    o->f2ae++;
    ret = obex_chSendFinal(o, 2, kind);
    if (ret == 0)
        ret = 2;
out:
    obex_unlock();
    return ret;
}
