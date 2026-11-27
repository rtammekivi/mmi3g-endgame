/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_lowerReady(struct obex_lower *l) __asm__("FUN_081e5ed0");
int obex_chSendFinal(struct obex *o, unsigned char op, unsigned char kind) __asm__("FUN_081e4a64");

int obex_srvRequest(struct obex *o, unsigned char op, int arg, int final) __asm__("FUN_081e32a8");

int obex_srvRequest(struct obex *o, unsigned char op, int arg, int final)
{
    int ret;
    unsigned int n;

    obex_lock();
    if (o == 0 || !obex_valid(o))
        ret = 18;
    else {
        n = o->f124;
        if (o->f2a4 != 0)
            ret = 11;
        else {
            o->f124 = 0;
            if (obex_lowerReady(o->ch.lower) == 0)
                ret = 4;
            else {
                if (n > obex_chLimit(&o->ch, op))
                    ret = 31;
                else {
                    o->f124 = 0;
                    switch (op) {
                    case 3:
                        ret = 30;
                        if (arg == 0)
                            goto out;
                        o->f298 = arg;
                        o->f2a4 = op;
                        break;
                    case 5:
                        o->ch.f29 = arg & 3;
                    default:
                        o->f2a4 = 1;
                    }
                    o->f2ad = op;
                    o->f2a2 = 0;
                    o->f2ac = 0x20;
                    o->f2a0 = n;
                    obex_chReset(&o->ch);
                    if (final == 0)
                        op |= 0x80;
                    o->f2ae++;
                    ret = obex_chSendFinal(o, op, o->f2a0 != 0);
                    if (ret == 0)
                        ret = 2;
                }
            }
        }
    }
out:
    obex_unlock();
    return ret;
}
