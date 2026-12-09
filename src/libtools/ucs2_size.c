extern int UTF8_Code(unsigned int code, char **out, int *avail);
extern int UTF8_Length(const char *s, int *n);

int UTF8_To_UCS2_Size(const char *s, int *size)
{
    int rc = UTF8_Length(s, size);
    if (rc == 0)
        *size = *size * 2 + 2;
    return rc;
}

int UCS2_To_UTF8_Size(const unsigned short *s, int *size)
{
    char buf[12];
    char *p;
    int avail;
    int rc;

    if (s == 0 || size == 0)
        return 0x501;
    *size = 1;
    while (*s != 0) {
        avail = 10;
        p = buf;
        rc = UTF8_Code(*s++, &p, &avail);
        if (rc != 0)
            return rc;
        *size += 10 - avail;
    }
    return 0;
}
