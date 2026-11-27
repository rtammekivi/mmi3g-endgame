/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_serverValid(struct obex *o) __asm__("FUN_081e5eec");

void obex_serverSetTarget(struct obex *o, int x) __asm__("FUN_081e4e14");
void obex_serverSetTarget(struct obex *o, int x)
{
    obex_lock();
    switch ((unsigned char)(o->f22c - 2)) {
    case 0:
    case 1:
        if (o == 0 || x == 0)
            break;
        if (obex_serverValid(o) == 0)
            break;
        o->f220 = x;
        if (o->f22c == 3)
            o->f224 = o->f8->f8(x);
    }
    obex_unlock();
}
