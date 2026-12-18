extern int UTF8_Decode(const char **pos, unsigned int *code);
extern int UTF8_Code(unsigned int code, char **out, int *avail);
extern int UTF8_To_Latin1_Size(const char *s, int *size);
extern int Latin1_To_UTF8_Size(const char *s, int *size);
extern int convert_malloc(const void *src, void *out, void *size, void *conv) __asm__("FUN_000209fc") __attribute__((visibility("hidden")));

int UTF8_To_Latin1(const char *src, char *out, int n)
{
    const char *p = src;
    unsigned int code;

    if (src == 0 || out == 0)
        return 0x501;
    while (*p != 0) {
        if (!UTF8_Decode(&p, &code))
            return 0x583;
        if (code > 0xff)
            code = 26;
        if (--n < 0)
            return 0x581;
        *out++ = code;
    }
    if (n == 0)
        return 0x581;
    *out = 0;
    return 0;
}

int Latin1_To_UTF8(const char *src, char *out, int n)
{
    char *start = 0;
    int rc;

    if ((src == 0 || out == 0) || n <= 0)
        return 0x501;
    while ((*src != 0) & (n > 0)) {
        start = out;
        rc = UTF8_Code((unsigned char)*src++, &out, &n);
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

int UTF8_To_Latin1_Malloc(const char *src, char **out)
{
    int rc = convert_malloc(src, out, UTF8_To_Latin1_Size, UTF8_To_Latin1);
    __asm__ volatile ("" : : "r"(rc));
    return rc;
}

int Latin1_To_UTF8_Malloc(const char *src, char **out)
{
    int rc = convert_malloc(src, out, Latin1_To_UTF8_Size, Latin1_To_UTF8);
    __asm__ volatile ("" : : "r"(rc));
    return rc;
}
