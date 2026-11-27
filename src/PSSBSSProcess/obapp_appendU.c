/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

void obapp_append(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n) __asm__("FUN_08223fa0");

void obapp_appendU(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n) __asm__("FUN_08223fe0");

void obapp_appendU(unsigned char *buf, unsigned short *pos, unsigned short max, const void *src, unsigned short n)
{
    obapp_append(buf, pos, max * 2, src, n);
}
