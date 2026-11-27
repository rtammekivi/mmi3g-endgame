/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

int sppch_uuidUnbind(void *rec, void *uuid) __asm__("FUN_081f38f4");
int obex_uuidRelease(void *p) __asm__("FUN_081f392c");
int sppch_sdpRemove(void *p) __asm__("FUN_081fa124");

int sppch_deinit(void) __asm__("FUN_081e83c0");

int sppch_deinit(void)
{
    unsigned char i;
    int ret;

    for (i = 0; i < 2; i++)
        if (sppch.ch[i].state != 0) {
            ret = 11;
            goto out;
        }
    for (i = 0; i < 2; i++)
        sppch_uuidUnbind(sppch.ch[i].f1c, &sppch.fab);
    ret = obex_uuidRelease(&sppch.fab);
    sppch_sdpRemove(sppch.f6c);
    sppch.f0 = 0;
out:
    return ret;
}
