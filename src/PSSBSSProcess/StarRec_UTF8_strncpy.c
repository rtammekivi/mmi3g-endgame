/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-unit-at-a-time -nopad */
int CSet_UTF8_Decode(const char **p, unsigned int *cp);

char *StarRec_UTF8_strncpy(char *dst, const char *src, unsigned int n)
{
    unsigned int i = 0;
    const char *next;
    unsigned int cp;

    if (dst == 0 || src == 0)
        return dst;
    while (*src != '\0' && i < n) {
        next = src;
        if (CSet_UTF8_Decode(&next, &cp) != 0)
            break;
        while (src != next)
            *dst++ = *src++;
        i++;
    }
    *dst = '\0';
    return dst;
}

int StarRec_UTF8_strnlen(const char *s, unsigned int size)
{
    int n = 0;
    unsigned int total = 0;
    int len;
    unsigned char c;

    if (s == 0)
        return 0;
    while (*s != '\0') {
        c = *s;
        len = (signed char)c >= 0 ? 1 : c <= 0xdf ? 2 : c <= 0xef ? 3 : 4;
        total += len;
        if (total >= size) {
            if (total > size)
                return n;
            return n + 1;
        }
        s += len;
        n++;
    }
    return n;
}
