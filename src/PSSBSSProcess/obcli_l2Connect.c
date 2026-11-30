/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
unsigned short obex_l2Mtu(void *l) __asm__("FUN_081f418c");
int obex_l2Send(void *l, struct obcli_tx *t) __asm__("FUN_081f3ee8");

int obcli_l2Connect(struct obcli_tx *t, void *ch, unsigned char op, unsigned char id, unsigned short n1,
                    unsigned char *d1, unsigned char id2, unsigned short n2, unsigned char *d2) __asm__("FUN_082264a4");

int obcli_l2Connect(struct obcli_tx *t, void *ch, unsigned char op, unsigned char id, unsigned short n1,
                    unsigned char *d1, unsigned char id2, unsigned short n2, unsigned char *d2)
{
    if (t->flags & 1)
        return 11;
    t->buf = t->data;
    bt_memset(t->buf, 0, 300);
    t->buf[0] = op;
    t->len = 4;
    if (d1 != 0) {
        t->buf[1] = 1;
        t->buf[4] = id;
        bt_putBE16(t->buf + 6, n1);
        bt_memcpy(t->buf + 8, d1, n1);
        t->len = n1 + 8;
        if ((n1 & 3) != 0 || n1 == 0)
            t->len = t->len - (n1 & 3) + 4;
        if (d2 != 0) {
            t->buf[1]++;
            t->buf[t->len] = id2;
            bt_putBE16(t->buf + t->len + 2, n2);
            bt_memcpy(t->buf + t->len + 4, d2, n2);
            t->len = n2 + t->len + 4;
            if ((n2 & 3) != 0 || n2 == 0)
                t->len = t->len - (n2 & 3) + 4;
        }
    }
    t->left = t->len;
    t->flags = 1;
    t->len = t->left < t->mtu ? t->left : t->mtu;
    t->len = obex_l2Mtu(ch) > t->len ? t->len : obex_l2Mtu(ch);
    t->left -= t->len;
    return obex_l2Send(ch, t);
}
