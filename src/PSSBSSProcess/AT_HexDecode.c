/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

void AT_HexDecode(char *s) __asm__("FUN_08114c74");

void AT_HexDecode(char *s)
{
    unsigned int i = 0;
    char v;

    while (s[i] != 0) {
        v = s[i];
        if (v >= '0' && v <= '9')
            v -= '0';
        else if (v >= 'A' && v <= 'F')
            v -= 'A' - 10;
        else if (v >= 'a' && v <= 'f')
            v -= 'a' - 10;
        else
            return;
        if (i & 1)
            s[i >> 1] |= v;
        else
            s[i >> 1] = v << 4;
        i++;
    }
    s[i >> 1] = 0;
}
