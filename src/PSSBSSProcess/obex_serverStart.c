/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_serverSetup(struct obex *o, unsigned char mode) __asm__("FUN_081e5f08");
int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void obex_serverEvent(struct obex *o, int ev) __asm__("FUN_081e53f8");

int obex_serverStart(struct obex *o, void *cb, unsigned char mode) __asm__("FUN_081e4bf0");

int obex_serverStart(struct obex *o, void *cb, unsigned char mode)
{
    int ret = 18;
    unsigned char i;

    obex_lock();
    if (o == 0 || cb == 0)
        ;
    else {
        ret = obex_serverSetup(o, mode);
        if (ret == 0) {
            bt_memset(&o->f220, 0, 124);
            if (obex_serverValid(o) == 0 || o->f8 == 0)
                ret = 18;
            else {
                o->f124 = ret;
                o->f238 = ret;
                {
                    register unsigned char z __asm__("r2") = 0;
                    __asm__ ("" : "+r"(z));
                    o->f22c = z;
                    o->f230 = cb;
                    o->f242 = z;
                }
                for (i = 0; i < 1; i++)
                    (&o->f298)[i] = 0;
                o->f294 = -1;
                o->ch.flags |= 2;
                {
                    register void (*cb)(struct obex *, int) __asm__("r1") = obex_serverEvent;
                    o->ch.cb = cb;
                }
                obex_chReset(&o->ch);
                ret = 0;
            }
        }
    }
    obex_unlock();
    return ret;
}
