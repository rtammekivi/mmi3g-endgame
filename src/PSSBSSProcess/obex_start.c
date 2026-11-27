/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_setup(struct obex *o, unsigned char mode) __asm__("FUN_081e5fb8");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void obex_cliChEvent(struct obex *o, int ev) __asm__("FUN_081e372c");

int obex_start(struct obex *o, void *cb, unsigned char mode) __asm__("FUN_081e3178");

int obex_start(struct obex *o, void *cb, unsigned char mode)
{
    int ret = 18;

    obex_lock();
    if (o == 0 || cb == 0)
        ;
    else {
        ret = obex_setup(o, mode);
        if (ret == 0) {
            bt_memset(&o->f298, 0, 28);
            if (obex_valid(o) == 0 || o->f8 == 0)
                ret = 18;
            else {
                o->f2a8 = (void (*)(unsigned char *))cb;
                o->f124 = 0;
                o->f2a4 = 0;
                o->ch.flags |= 1;
                o->ch.cb = obex_cliChEvent;
                obex_chReset(&o->ch);
            }
        }
    }
    obex_unlock();
    return ret;
}
