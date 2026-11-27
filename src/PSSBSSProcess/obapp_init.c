/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void obex_lock(void) __asm__("FUN_081e63c8");
void obex_unlock(void) __asm__("FUN_081e63e4");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

int obapp_init(void) __asm__("FUN_082230f4");
unsigned char obapp_slotFree(unsigned char *slot, unsigned char kind) __asm__("FUN_08223190");

int obapp_init(void)
{
    unsigned char i;

    obex_lock();
    bt_memset(&obapp_pool2, 0, sizeof(obapp_pool2));
    bt_memset(&obapp_pool1, 0, sizeof(obapp_pool1));
    for (i = 0; i < 1; i++) {
        obapp_pool2.e[i].id = i;
        obapp_pool2.e[i].used = 0;
        obapp_pool1.e[i].id = i;
        obapp_pool1.e[i].used = 0;
    }
    obapp_pool2.init = 1;
    obapp_pool1.init = 1;
    obex_unlock();
    return 1;
}

unsigned char obapp_slotFree(unsigned char *slot, unsigned char kind)
{
    unsigned char i;

    for (i = 0; i < 1; i++) {
        if (kind == 1) {
            if (obapp_pool1.e[i].used == 0) {
                *slot = i;
                return 1;
            }
        } else if (kind == 2) {
            if (obapp_pool2.e[i].used == 0) {
                *slot = i;
                return 1;
            }
        }
    }
    return 0;
}
