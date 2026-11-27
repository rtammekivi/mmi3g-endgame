/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void dl_remove(struct dl *n) __asm__("FUN_081ea160");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_os_getTime(void) __asm__("FUN_081d5bd0");
void bt_putBE32(unsigned char *p, unsigned v) __asm__("FUN_081ea0ec");

int bt_sdpDbTouch(void) __asm__("FUN_081f8c3c");

int bt_sdpDbTouch(void)
{
    if (!dl_contains(&bt_glob.sdp.recs, &bt_glob.sdp.self))
        return 1;
    dl_remove(&bt_glob.sdp.self);
    bt_putBE32(bt_glob.sdp.state, bt_os_getTime());
    dl_append(&bt_glob.sdp.recs, &bt_glob.sdp.self);
    return 0;
}
