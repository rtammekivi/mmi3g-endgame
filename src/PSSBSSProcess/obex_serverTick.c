/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

struct obex_cbs {
    void *f0;
    void *f4;
    void *f8;
    void (*f12)(struct obex *o, int ev);
};

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");
void obex_serverReset(struct obex *o) __asm__("FUN_081e4d4c");
int obex_serverReply(struct obex *o, unsigned char op, unsigned char code) __asm__("FUN_081e4a20");
extern struct obex_cbs obex_cbs __asm__("d_08386cdc");
extern unsigned char obex_btState __asm__("d_083d5444");

void obex_serverTick(struct obex *o) __asm__("FUN_081e5008");

void obex_serverTick(struct obex *o)
{
    int len;
    char st;
    unsigned int op;

    obex_lock();
    if (o != 0 && obex_serverValid(o) && o->f240 != 0) {
        st = o->f22c;
        o->f240--;
        o->f236 = 0;
        if (st == 3)
            obex_cbs.f12(o, 7);
        if (o->f228 == 0) {
            o->f228 = o->f124;
            o->f124 = 0;
            len = o->f228 + o->f242;
            if (len > 0) {
                if (len > obex_chLimit(&o->ch, o->ch.f22)) {
                    obex_serverReset(o);
                    o->f235 = 0xd0;
                } else
                    o->f236 = 10;
            }
        }
        o->f22a = 0;
        if (o->f235 == 0xa0) {
            op = o->ch.f22 & 0x7f;
            if (op - 2 <= 1 || op == 5) {
                obex_btState = 14;
                ((void (*)(unsigned char *))o->f230)(&obex_btState);
            }
        }
        o->f23c = 0;
        obex_serverReply(o, o->f235, o->f236);
    }
    obex_unlock();
}
