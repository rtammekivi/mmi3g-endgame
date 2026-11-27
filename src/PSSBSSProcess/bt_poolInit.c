/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int bt_globClear(void) __asm__("FUN_08227690");
int bt_poolInit(void) __asm__("FUN_082276b8");

#define DL_INIT(h) ((h)->next = (h)->prev = (h))

int bt_globClear(void)
{
    bt_memset(&bt_glob, 0, 0x124f0);
    return 1;
}

int bt_poolInit(void)
{
    unsigned int i;
    unsigned char *p;

    DL_INIT(&bt_glob.bufq[0]);
    DL_INIT(&bt_glob.bufq[1]);
    DL_INIT(&bt_glob.bufq[2]);
    p = bt_glob.mem1[0];
    for (i = 0; i < 8; i++) {
        bt_glob.buf1[i].flags |= 8;
        bt_glob.buf1[i].data = p;
        dl_insertTail(&bt_glob.bufq[0], &bt_glob.buf1[i].dl);
        p += 0x103;
    }
    p = bt_glob.mem2[0];
    for (i = 0; i < 8; i++) {
        bt_glob.buf2[i].flags |= 4;
        bt_glob.buf2[i].data = p;
        dl_insertTail(&bt_glob.bufq[1], &bt_glob.buf2[i].dl);
        p += 0x324;
    }
    p = bt_glob.mem3[0];
    for (i = 0; i < 127; i++) {
        bt_glob.buf3[i].flags |= 2;
        bt_glob.buf3[i].data = p;
        dl_insertTail(&bt_glob.bufq[2], &bt_glob.buf3[i].dl);
        p += 0x101;
    }
    return 0;
}
