/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-unit-at-a-time -nopad */
int StarRec_UTF8_strnlen(const char *s, unsigned int size);
char *StarRec_UTF8_strncpy(char *dst, const char *src, unsigned int n);
char *StarRec_PAL_strncat(char *dst, const char *src, unsigned int n);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int CSet_UTF8_Decode(const char **p, unsigned int *cp);
unsigned int StarRec_UTF8_strnsize(const char *s, unsigned int n);

char *StarRec_UTF8_strsizecpy(char *dst, const char *src, unsigned int size)
{
    int n;

    if (dst == 0 || src == 0)
        return 0;
    n = StarRec_UTF8_strnlen(src, size - 1);
    if (n == 0) {
        *dst = '\0';
        return dst;
    }
    StarRec_UTF8_strncpy(dst, src, n);
    return dst;
}

unsigned int StarRec_UTF8_strnsize(const char *s, unsigned int n)
{
    unsigned int size = 0;
    unsigned int i = 0;
    unsigned int max;
    const char *prev;
    unsigned int cp;

    if (s == 0)
        return 0;
    max = n;
    while (*s != '\0' && i < max) {
        prev = s;
        if (CSet_UTF8_Decode(&s, &cp) != 0)
            return 0;
        i++;
        size += s - prev;
    }
    return size;
}

char *StarRec_UTF8_strncat(char *dst, const char *src, unsigned int n)
{
    return StarRec_PAL_strncat(dst, src, StarRec_UTF8_strnsize(src, n));
}

int StarRec_UTF8_strncmp(const char *a, const char *b, unsigned int n)
{
    int sa = StarRec_UTF8_strnsize(a, n);
    int sb = StarRec_UTF8_strnsize(b, n);
    int len;
    int r;

    len = sb < sa ? sa : sb;
    r = StarRec_PAL_strncmp(a, b, len);
    if (r != 0)
        r = r > 0 ? 1 : -1;
    return r;
}

int StarRec_UTF8_strsizecmp(const char *a, const char *b, unsigned int size)
{
    int la = StarRec_UTF8_strnlen(a, size);
    int lb = StarRec_UTF8_strnlen(b, size);
    int sa = StarRec_UTF8_strnsize(a, la);
    int sb = StarRec_UTF8_strnsize(b, lb);
    int len;
    int r;

    len = sb < sa ? sa : sb;
    r = StarRec_PAL_strncmp(a, b, len);
    if (r != 0)
        r = r > 0 ? 1 : -1;
    return r;
}

int StarRec_UTF8_check(const char *s)
{
    int follow = 0;
    unsigned char c;

    if (s == 0)
        return 0;
    while (*s != '\0') {
        c = *s;
        if (follow == 0) {
            if ((signed char)c >= 0)
                follow = 1;
            else if ((c & 0xe0) == 0xc0)
                follow = 2;
            else if ((c & 0xf0) == 0xe0)
                follow = 3;
            else if ((c & 0xf8) == 0xf0)
                follow = 4;
            else
                return 0;
        } else if ((c & 0xc0) != 0x80)
            return 0;
        s++;
        follow--;
    }
    if (follow == 0)
        return 1;
    return 0;
}

int CSet_UTF8_Decode(const char **pp, unsigned int *cp)
{
    unsigned char c;
    int mask;
    int len;

    *cp = 0;
    if (*pp == 0)
        return 3;
    c = **pp;
    mask = 0x7f;
    len = 1;
    if ((signed char)c < 0) {
        mask = 0x1f;
        len = 2;
        if (c > 0xdf) {
            mask = 0xf;
            len = 3;
            if (c > 0xef) {
                mask = 7;
                len = 4;
            }
        }
    }
    while (len--) {
        *cp <<= 6;
        *cp += mask & *(*pp)++;
        mask = 0x3f;
    }
    return 0;
}
