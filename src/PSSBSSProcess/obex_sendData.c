/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

int obex_send(struct obex *o, unsigned char *p, unsigned short n) __asm__("FUN_081e4298");

int obex_sendData(struct obex *o, unsigned char *p, unsigned short n) __asm__("FUN_081e63b0");

int obex_sendData(struct obex *o, unsigned char *p, unsigned short n)
{
    return obex_send(o, p, n);
}
