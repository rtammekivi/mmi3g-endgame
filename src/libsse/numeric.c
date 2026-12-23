static int is_numeric(const char *s)
{
    if (s == 0)
        return 0;
    while (*s != 0) {
        if ((unsigned char)(*s - '0') > 9)
            return 0;
        s++;
    }
    return 1;
}

extern int is_unsigned_numeric(const char *s) __attribute__((alias("is_numeric")));

int is_signed_numeric(const char *s)
{
    unsigned char c;

    if (s == 0)
        return 0;
    c = *s;
    if ((c == '-') | (c == '+')) {
        s++;
        if (s == 0)
            return 0;
    }
    return is_numeric(s);
}

int parse_uint(const char *s)
{
    int v = 0;

    while (*s != 0) {
        char c = *s;
        if ((unsigned char)(c - '0') > 9)
            break;
        v = v * 10 + (unsigned char)c - '0';
        s++;
    }
    return v;
}
