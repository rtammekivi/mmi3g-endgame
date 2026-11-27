/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
void bt_hciScoConnComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081f1e6c");
void bt_lnkConnSetup(struct bt_lnk *l) __asm__("FUN_081ef444");

void bt_hciConnComplete(unsigned char ev, unsigned char *p) __asm__("FUN_081ef55c");

void bt_hciConnComplete(unsigned char ev, unsigned char *p)
{
    struct bt_lnk *l;
    unsigned int i;
    unsigned char m;

    if (p[9] == 0 || p[9] == 2) {
        bt_hciScoConnComplete(ev, p);
        return;
    }
    for (i = 0; i <= 6; i++) {
        l = &bt_glob.lnk[i];
        if (l->used >= 1 && l->used <= 2
            && (bt_os_memeq(l->addr, 6, p + 3, 6) || bt_glob.f2018[0] == 1))
            break;
    }
    if (i > 6)
        return;
    bt_glob.f2018[0]--;
    bt_glob.f31 = p[0];
    l->handle = le16_get(p + 1);
    m = p[10];
    if (m)
        l->f7b = 2;
    else
        l->f7b = m;
    bt_lnkConnSetup(l);
}
