/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int bt_isValidUtf8(const char *s) __asm__("FUN_08200f48");

int bt_isValidUtf8(const char *s)
{
    int more = 0;
    unsigned char c;

    if (s == 0)
        return 0;
    while (*s != 0) {
        c = *s;
        if (more == 0) {
            if ((signed char)c >= 0)
                more = 1;
            else if ((c & 0xe0) == 0xc0)
                more = 2;
            else if ((c & 0xf0) == 0xe0)
                more = 3;
            else if ((c & 0xf8) == 0xf0)
                more = 4;
            else
                return 0;
        } else if ((c & 0xc0) != 0x80)
            return 0;
        s++;
        more--;
    }
    if (more == 0)
        return 1;
    return 0;
}
