extern int utf8_count(const char *s, int *n) __asm__("FUN_0001f8bc");
extern int utf8_put(unsigned int c, char **p, int *avail) __asm__("FUN_0001f810");

int utf8_count_ucs2(const char *s, int *n) __asm__("FUN_0001f950");

int utf8_count_ucs2(const char *s, int *n)
{
    int rc = utf8_count(s, n);

    if (rc == 0)
        *n = *n * 2 + 2;
    return rc;
}

int ucs2_utf8_len(unsigned short *s, int *n) __asm__("FUN_0001f988");

int ucs2_utf8_len(unsigned short *s, int *n)
{
    int rc = 0;
    char buf[12];
    char *p;
    int avail;

    *n = 1;
    while ((*s != 0) & (rc == 0)) {
        p = buf;
        avail = 10;
        rc = utf8_put(*s++, &p, &avail);
        if (rc == 0)
            *n += 10 - avail;
    }
    return rc;
}
