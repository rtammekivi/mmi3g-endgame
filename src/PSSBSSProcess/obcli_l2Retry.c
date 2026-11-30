/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

unsigned short obex_l2Mtu(void *l) __asm__("FUN_081f418c");
int obex_l2Send(void *l, struct obcli_tx *t) __asm__("FUN_081f3ee8");

void obcli_l2Retry(struct obcli_tx *t, void *ch) __asm__("FUN_08226638");

void obcli_l2Retry(struct obcli_tx *t, void *ch)
{
    t->buf += t->len;
    t->len = t->left < t->mtu ? t->left : t->mtu;
    t->len = obex_l2Mtu(ch) > t->len ? t->len : obex_l2Mtu(ch);
    t->left -= t->len;
    obex_l2Send(ch, t);
}
