/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int btpool_clear(void) __asm__("FUN_08232154");
int btpool_init(void) __asm__("FUN_08213ba8");

int btpool_init(void)
{
    int ret = btpool_clear();
    unsigned char i;

    if (ret != 0) {
        btpool.free.next = btpool.free.prev = &btpool.free;
        for (i = 0; i < 7; i++) {
            bt_memset(&btpool.ent[i], 0, sizeof(btpool.ent[i]));
            dl_insertTail(&btpool.free, &btpool.ent[i].link);
        }
        btpool_bufFree.next = btpool_bufFree.prev = &btpool_bufFree;
        for (i = 0; i < 8; i++) {
            bt_memset(&btpool_bufs.buf[i], 0, sizeof(btpool_bufs.buf[i]));
            dl_insertTail(&btpool_bufFree, &btpool_bufs.buf[i].link);
        }
        btpool_bufs.used.next = btpool_bufs.used.prev = &btpool_bufs.used;
        btpool_used.next = btpool_used.prev = &btpool_used;
    }
    return ret;
}
