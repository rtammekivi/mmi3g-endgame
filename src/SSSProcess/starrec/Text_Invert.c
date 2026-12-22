/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

void Text_Invert(char *dst, int size, const char *src) __asm__("FUN_080a8d7c");

void Text_Invert(char *dst, int size, const char *src)
{
    while (*src != 0)
        *dst++ = ~*src++;
    *dst = 0;
}
