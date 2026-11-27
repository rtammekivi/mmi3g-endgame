/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");

unsigned char obapp_slotAlloc(unsigned char kind, unsigned char type) __asm__("FUN_08223e10");

unsigned char obapp_slotAlloc(unsigned char kind, unsigned char type)
{
    unsigned char i;

    obex_lock();
    if (kind == 2) {
        for (i = 0; i < obapp_pool2.n; i++)
            if (obapp_pool2.e[i].h[type] == 0) {
                obex_unlock();
                return obapp_pool2.e[i].id;
            }
    } else if (kind == 1) {
        for (i = 0; i < obapp_pool1.n; i++)
            if (obapp_pool1.e[i].h[type] == 0) {
                obex_unlock();
                return obapp_pool1.e[i].id;
            }
    }
    obex_unlock();
    return 0xff;
}
