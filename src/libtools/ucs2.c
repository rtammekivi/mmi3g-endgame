extern int UTF8_Decode(const char **pos, unsigned int *code);
extern int UTF8_Code(unsigned int code, char **out, int *avail);

int UTF8_To_UCS2(const char *src, unsigned short *out, int n)
{
    const char *p = src;
    unsigned int code;

    if (src == 0 || out == 0)
        return 0x501;
    while (*p != 0) {
        if (!UTF8_Decode(&p, &code))
            return 0x583;
        if (code > 0xffff)
            code = 0xfffd;
        n -= 2;
        if (n < 0)
            return 0x581;
        *out++ = code;
    }
    if ((unsigned int)n <= 1)
        return 0x581;
    *out = 0;
    return 0;
}

int UCS2_To_UTF8(const unsigned short *src, char *out, int n)
{
    char *start = 0;
    int rc;

    if ((src == 0 || out == 0))
        return 0x501;
    while ((*src != 0) & (n > 0)) {
        start = out;
        rc = UTF8_Code(*src++, &out, &n);
        if (rc != 0)
            return rc;
    }
    if (n == 0) {
        if (start != 0)
            *start = 0;
        return 0x581;
    }
    *out = 0;
    return 0;
}
