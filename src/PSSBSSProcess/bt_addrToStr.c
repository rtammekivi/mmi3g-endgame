/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

char *bt_addrToStr(const unsigned char *a, char *buf) __asm__("FUN_081e98cc");

char *bt_addrToStr(const unsigned char *a, char *buf)
{
    char *p = buf;
    int i;
    unsigned char b;
    unsigned char c;

    a += 5;
    for (i = 6; i != 0; i--) {
        c = *a >> 4;
        b = *a-- & 15;
        if (c <= 9)
            *p = c + 48;
        else
            *p = c + 55;
        p++;
        if (b <= 9)
            *p = b + 48;
        else
            *p = b + 55;
        p++;
        *p++ = 58;
    }
    p[-1] = i;
    return buf;
}
