/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int bt_hexDigit(int v) __asm__("FUN_081fa9a8");

void bt_fmtInt(int v, int base, char *p) __asm__("FUN_081fa9c4");

void bt_fmtInt(int v, int base, char *p)
{
    int neg = 0;
    int started = 0;
    int d;
    char c;

    if (base == 16) {
        *p++ = '0';
        *p++ = 'x';
        *p++ = bt_hexDigit(v >> 20);
        *p++ = bt_hexDigit(v >> 16);
        *p++ = bt_hexDigit(v >> 12);
        *p++ = bt_hexDigit(v >> 8);
        *p++ = bt_hexDigit(v >> 4);
        *p++ = bt_hexDigit(v);
        *p++ = ' ';
    } else {
        d = 1000000;
        if (v < 0) {
            v = -v;
            neg = 1;
        }
        for (; d != 0; d /= 10) {
            if ((c = v / d) != 0 || (started != 0 || d == 1)) {
                if (!started) {
                    if (neg)
                        *p++ = '-';
                    started = 1;
                }
                *p++ = c + '0';
            }
            v %= d;
        }
    }
    *p = 0;
}



