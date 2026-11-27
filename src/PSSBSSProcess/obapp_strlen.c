/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

unsigned short obapp_ustrsize(const unsigned short *s) __asm__("FUN_082239b0");
unsigned short obapp_strsize(const char *s) __asm__("FUN_082239d0");

unsigned short obapp_ustrsize(const unsigned short *s)
{
    const unsigned short *p = s;

    while (*p != 0)
        p++;
    return (const char *)p - (const char *)s;
}

unsigned short obapp_strsize(const char *s)
{
    const char *p = s;

    while (*p != 0)
        p++;
    return p - s;
}
