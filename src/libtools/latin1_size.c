int UTF8_Length(const char *s, int *n)
{
    if (s == 0 || n == 0)
        return 0x501;
    *n = 0;
    while (*s != 0) {
        if ((*s & 0xc0) != 0x80)
            (*n)++;
        s++;
    }
    return 0;
}

int UTF8_To_Latin1_Size(const char *s, int *size)
{
    int rc = UTF8_Length(s, size);
    if (rc == 0)
        (*size)++;
    return rc;
}

int Latin1_To_UTF8_Size(const char *s, int *size)
{
    if (s == 0 || size == 0)
        return 0x501;
    *size = 1;
    while (*s != 0) {
        *size += *s++ < 0 ? 2 : 1;
    }
    return 0;
}
