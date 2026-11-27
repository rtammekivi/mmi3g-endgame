/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "btstack.h"

int bt_l2init(void) __asm__("FUN_082294a8");
void bt_l2idle(void) __asm__("FUN_08229560");

int bt_l2init(void)
{
    unsigned int i;
    struct dl *q;

    for (i = 0; i < 6; i++)
        bt_glob.l2reg[i] = 0;
    for (i = 0; i < 0x2b; i++) {
        bt_glob.l2ch[i].st = 0;
        bt_glob.l2ch[i].cid = 0;
    }
    q = &bt_glob.sigq;
    q->prev = q;
    q->next = q;
    for (i = 0; i < 16; i++)
        dl_insertTail(&bt_glob.sigq, &bt_glob.pkts[i].dl);
    bt_glob.bcLnk.used = 4;
    bt_glob.bcLnk.handle = 0x8f00;
    q = &bt_glob.bcLnk.q8c;
    q->next = q;
    q->prev = q;
    bt_glob.sigId = 1;
    bt_glob.sigFlags = 1;
    return 0;
}

void bt_l2idle(void)
{
}
