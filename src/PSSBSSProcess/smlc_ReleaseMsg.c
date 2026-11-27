/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

extern const char smlc_typeNotification[] __asm__("s_082e3ac8");

unsigned char bt_os_strcmp(const char *a, const char *b) __asm__("FUN_081d5c94");
void smlc_Unqueue(void *wbx, struct smlc_msg *m) __asm__("FUN_080c742c");

int smlc_ReleaseMsg(struct smlc_msg *m, int restart) __asm__("FUN_080c4e1c");

int smlc_ReleaseMsg(struct smlc_msg *m, int restart)
{
    if (m != &smlc.msg || !(smlc.flags & 64))
        return 1;
    smlc.flags &= ~0xc0;
    if (bt_os_strcmp(smlc.ev.u.data, smlc_typeNotification) == 0) {
        m->pos = m->len = 0;
    } else
        smlc_Unqueue(smlc.wbx, m);
    if (restart)
        smlc_StartTimer(512);
    smlc_Notify(14, 200);
    return 0;
}
