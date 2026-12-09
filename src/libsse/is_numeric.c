int is_numeric(const char *s)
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
