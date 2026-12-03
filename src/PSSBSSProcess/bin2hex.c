/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int bin2hex(const char *src, int len, char *dst)
{
    int ret = 3;
    int c;
    unsigned char hi;
    unsigned char lo;

    if (src == 0 || dst == 0)
        return ret;
    for (; len != 0; len--) {
        c = *src++;
        hi = (c & 0xf0) >> 4;
        lo = c & 0x0f;
        if (hi < 10)
            *dst = hi + '0';
        else
            *dst = hi + '7';
        dst++;
        if (lo < 10)
            *dst = lo + '0';
        else
            *dst = lo + '7';
        dst++;
    }
    *dst = '\0';
    return 0;
}

int hex2bin(const char *src, unsigned char *dst)
{
    unsigned char hi;
    unsigned char lo;

    if (src == 0 || dst == 0)
        return 3;
    while (*src != '\0') {
        hi = *src++;
        if (hi > 'z')
            return 1;
        if (hi > '`')
            hi -= 87;
        else if (hi > 'Z')
            return 1;
        else if (hi > '@')
            hi -= 55;
        else if (hi > '9')
            return 1;
        else if (hi > ')')
            hi -= 48;
        else
            return 1;
        if (src == 0)
            return 4;
        lo = *src++;
        if (lo > 'z')
            return 1;
        if (lo > '`')
            lo -= 87;
        else if (lo > 'Z')
            return 1;
        else if (lo > '@')
            lo -= 55;
        else if (lo > '9')
            return 1;
        else if (lo > ')')
            lo -= 48;
        else
            return 1;
        *dst++ = lo | (hi << 4);
    }
    return 0;
}
