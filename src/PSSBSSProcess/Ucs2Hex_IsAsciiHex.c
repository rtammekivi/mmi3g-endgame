/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Ucs2Hex_IsAsciiHex(const char *s) __asm__("FUN_08163fa0");

int Ucs2Hex_IsAsciiHex(const char *s)
{
    int ret = 0;
    int ok = 0;
    int i = 0;

    if (s != 0 && *s != 0)
        ok = 1;
    while (ok) {
        if (s[i] == '0') {
            i++;
            if (s[i] == '0') {
                i++;
                if ((unsigned char)(s[i] - '2') <= 1) {
                    i++;
                    if ((unsigned char)(s[i] - '0') <= 9 || (unsigned char)(s[i] - 'A') <= 5 || (unsigned char)(s[i] - 'a') <= 5)
                        i++;
                    else
                        ok = 0;
                } else
                    ok = 0;
            } else
                ok = 0;
        } else if (s[i] != 0)
            ok = 0;
        else {
            ok = 0;
            ret = 1;
        }
    }
    return ret;
}
