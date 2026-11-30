/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

struct obex_tag {
    unsigned char id;
    unsigned char len;
    char pad2[2];
    const unsigned char *data;
    unsigned char dataLen;
    char pad9;
    unsigned short left;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

int obex_nextTag(struct obex *o, struct obex_tag *t) __asm__("FUN_081e408c");

int obex_nextTag(struct obex *o, struct obex_tag *t)
{
    int ret = 0;
    const unsigned char *p;
    unsigned short n;
    int avail;
    unsigned char cnt;
    int m;

    if (o == 0 || t == 0)
        return 0;
    obex_lock();
    if (o->ch.f14 == 0) {
        o->tstate = 0;
        p = 0;
        n = 0;
        goto out;
    }
    p = o->tcur;
    n = o->tleft;
    if (p == 0) {
        p = (const unsigned char *)o->ch.f4;
        n = o->ch.f14;
    }
    while (n != 0) {
        switch (o->tstate) {
        case 0:
            o->tid = *p++;
            o->tstate = 1;
            n--;
            break;
        case 1:
            o->tlen = *p++;
            o->tstate = 2;
            o->tgot = 0;
            n--;
        case 2:
            avail = o->tlen - o->tgot;
            m = n;
            if (n > avail)
                m = avail;
            t->id = o->tid;
            cnt = m;
            t->len = o->tlen;
            if (o->tlen > cnt && o->tlen != 0xff) {
                bt_memcpy(o->tbuf + o->tgot, p, cnt);
                o->tgot += cnt;
                t->data = o->tbuf;
                t->dataLen = o->tlen;
                n -= cnt;
                p += cnt;
                t->left = t->len - o->tgot;
                ret = t->left == 0;
            } else {
                t->data = p;
                t->dataLen = cnt;
                n -= cnt;
                o->tgot += cnt;
                t->left = t->len - o->tgot;
                p += cnt;
                ret = 1;
            }
            if (ret) {
                if (t->left == 0)
                    o->tstate = 0;
                goto out;
            }
            break;
        }
    }
    p = 0;
out:
    __asm__ ("" : : "r" (o));
    o->tcur = p;
    o->tleft = n;
    obex_unlock();
    return ret;
}
