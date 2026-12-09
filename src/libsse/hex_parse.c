extern unsigned int StarRec_PAL_strlen(const char *s);

int hex_parse(const char *s)
{
    int v = 0;

    if (s == 0)
        return 0;
    if (StarRec_PAL_strlen(s) > 1) {
        unsigned char c1 = s[1];

        if (s[0] == '0' && (c1 == 'x' || c1 == 'X'))
            s += 2;
    }
    while (*s != 0) {
        unsigned char c = *s;

        if ((unsigned char)(c - '0') <= 9)
            v = (v << 4) + c - '0';
        else if ((unsigned char)(c - 'a') <= 5)
            v = (v << 4) + c - 'a' + 10;
        else if ((unsigned char)(c - 'A') <= 5)
            v = (v << 4) + c - 'A' + 10;
        else
            break;
        s++;
    }
    return v;
}
