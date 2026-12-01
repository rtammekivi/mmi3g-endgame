/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

void obapp_append(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n) __asm__("FUN_08223fa0");

void obapp_append(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n)
{
    int p = *pos;
    int len = n;
    int room = max - p;
    unsigned short m;

    buf += p;
    if (len > room)
        len = room;
    m = len;
    bt_memcpy(buf, src, m);
    *pos += m;
}
