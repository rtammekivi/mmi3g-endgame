/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
unsigned short obex_l2Mtu(void *l) __asm__("FUN_081f418c");
int obex_l2Send(void *l, struct obcli_tx *t) __asm__("FUN_081f3ee8");

int obcli_l2Send(struct obcli_tx *t, void *ch, const void *data, unsigned short n) __asm__("FUN_082266b4");

int obcli_l2Send(struct obcli_tx *t, void *ch, const void *data, unsigned short n)
{
    if (t->flags & 1)
        return 11;
    if (n > 300)
        return 1;
    t->buf = t->data;
    bt_memset(t->buf, 0, 300);
    bt_memcpy(t->buf, data, n);
    t->flags = 1;
    t->left = n;
    t->len = n;
    t->len = t->left < t->mtu ? t->left : t->mtu;
    t->len = obex_l2Mtu(ch) > t->len ? t->len : obex_l2Mtu(ch);
    t->left -= t->len;
    return obex_l2Send(ch, t);
}
