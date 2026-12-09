extern unsigned int StarRec_PAL_strlen(const char *s);

int UCS2_Length(const unsigned short *s, int *n)
{
    int len;

    if (s == 0 || n == 0)
        return 0x501;
    *n = 0;
    len = 0;
    if (*s++ != 0) {
        do {
            len++;
        } while (*s++ != 0);
        *n = len;
    }
    return 0;
}

int UCS2_Replacements(const unsigned short *s, int *n)
{
    if (s == 0 || n == 0)
        return 0x501;
    *n = 0;
    while (*s != 0) {
        if (*s == 0xfffd)
            (*n)++;
        s++;
    }
    return 0;
}

int UTF8_Bytes(const char *s, int *n)
{
    if (s == 0 || n == 0)
        return 0x501;
    *n = StarRec_PAL_strlen(s) + 1;
    return 0;
}

int UTF8_At(const char *s, int idx, const char **out)
{
    if ((s == 0 || out == 0) || idx < 0)
        return 0x501;
    while (*s != 0) {
        if ((*s & 0xc0) != 0x80) {
            if (idx != 0)
                idx--;
            else {
                *out = s;
                return 0;
            }
        }
        s++;
    }
    return 0x501;
}
