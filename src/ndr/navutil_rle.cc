/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb */
char *rleDecode(const char *src, char *dst, int size, int *len) __asm__("FUN_08080a12");
char *rleDecode(const char *src, char *dst, int size, int *len)
{
    int n = 0;
    int i = 0;
    if (!src)
        return 0;
    while (src[i]) {
        if (src[i] == '\xa8') {
            i++;
            char ch = src[i];
            i++;
            int cnt = 3;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = ch;
                n++;
            }
        } else if (src[i] == '\xa9') {
            i++;
            char ch = src[i++];
            int cnt = (unsigned char)src[i++] - 0x21;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = ch;
                n++;
            }
        } else if ((unsigned char)src[i] > 0xa9) {
            int cnt = (unsigned char)src[i++] - 0xa8;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = '%';
                n++;
            }
        } else {
            if (n < size)
                dst[n] = src[i];
            n++;
            i++;
        }
    }
    if (len)
        *len = n;
    if (n < size) {
        dst[n] = 0;
        return dst;
    }
    return 0;
}

char *rleEncode(char *s, int *len) __asm__("FUN_08080c4c");
char *rleEncode(char *s, int *len)
{
    char *d = s;
    int i = 0;
    int o = 0;
    if (!s)
        return 0;
    while (s[i]) {
        int n = 1;
        while (s[i + n] && s[i] == s[i + n])
            n++;
        while (n > 0) {
            if (n > 1 && s[i] == '%') {
                int k = n > 15 ? 15 : n;
                d[o++] = k + 0xa8;
                i += k;
                n -= k;
            } else if (n == 3) {
                char c = s[i];
                d[o++] = 0xa8;
                d[o++] = c;
                i += 3;
                n = 0;
            } else if (n > 3) {
                int k = n > 19 ? 19 : n;
                char c = s[i];
                d[o++] = 0xa9;
                d[o++] = c;
                d[o++] = ((k - 4) & 0x7f) + 0x25;
                n -= k;
                i += k;
            } else {
                d[o++] = s[i++];
                n--;
            }
        }
    }
    d[o] = 0;
    if (len)
        *len = o;
    return d;
}
