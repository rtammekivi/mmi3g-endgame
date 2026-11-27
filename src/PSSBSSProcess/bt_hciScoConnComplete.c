/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

extern unsigned char bt_scoSt __asm__("d_083d6efc");

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
void bt_scoNotify(struct bt_sco *s, unsigned char ev) __asm__("FUN_081f1a00");

void bt_hciScoConnComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081f1e6c");

void bt_hciScoConnComplete(unsigned char ev, unsigned char *p)
{
    struct bt_sco *s = &bt_glob.sco1;
    int fail = 0;

    if ((bt_scoSt == 6 || bt_scoSt == 2) && bt_os_memeq(s->lnk->addr, 6, p + 3, 6))
        ;
    else
        fail = 1;
    if (fail)
        return;
    bt_glob.f31 = *p++;
    s->handle = le16_get(p);
    if (s->st == 6)
        bt_scoNotify(s, 16);
    else
        bt_scoNotify(s, 5);
}
