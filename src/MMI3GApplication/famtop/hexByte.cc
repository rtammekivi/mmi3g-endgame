/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int f09229704(unsigned char *out, const unsigned char *s) __asm__("FUN_09229704");
int f09229704(unsigned char *out, const unsigned char *s)
{
    if (((out != 0) & (s != 0)) == 0)
        return 0;
    *out = 0;
    for (; *s; s++) {
        *out = *out * 16;
        if (*s >= '0' && *s <= '9')
            *out = *out + *s - '0';
        else if (*s >= 'a' && *s <= 'f')
            *out = *out + *s - 'a' + 10;
        else if (*s >= 'A' && *s <= 'F')
            *out = *out + *s - 'A' + 10;
        else if (*s != 'x')
            return 0;
    }
    return 1;
}
