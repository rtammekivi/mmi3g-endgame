char *rleEncode(char *s, int *len) __asm__("FUN_08080c4c");
char *rleEncode(char *s, int *len)
{
    int i = 0;
    int o = 0;
    if (!s)
        return 0;
    while (s[i]) {
        char *p = s + i;
        int n = 1;
        while (p[n] && p[0] == p[n])
            n++;
        while (n > 0) {
            if (n > 1 && s[i] == '%') {
                int k = n > 15 ? 15 : n;
                s[o++] = k + 0xa8;
                i += k;
                n -= k;
            } else if (n == 3) {
                char c = s[i];
                i += 3;
                s[o] = 0xa8;
                s[o + 1] = c;
                o += 2;
                n = 0;
            } else if (n > 3) {
                int k = n > 19 ? 19 : n;
                char c = s[i];
                s[o] = 0xa9;
                s[o + 1] = c;
                s[o + 2] = ((k - 4) & 0x7f) + 0x25;
                o += 3;
                n -= k;
                i += k;
            } else {
                s[o++] = s[i++];
                n--;
            }
        }
    }
    s[o] = 0;
    if (len)
        *len = o;
    return s;
}
