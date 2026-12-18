static char ident_buf[8];

unsigned int ident_key2chars(int key, int *ext)
{
    unsigned int chars = 0;
    char *out = (char *)&chars;
    int i;

    for (i = 0; i <= 3; i++) {
        int c = (key >> (i * 6)) & 63;
        if (c == 0)
            break;
        if ((unsigned)(c - 10) <= 9)
            c += 38;
        else if ((unsigned)(c - 20) <= 30)
            c += 45;
        else if (c == 9)
            c = 95;
        else
            c = 63;
        out[i] = c;
    }
    *ext = (int)(key & 0xff000000) >> 24;
    return chars;
}

int ident_chars2str(unsigned int chars, char *out)
{
    char *in = (char *)&chars;
    int i;
    int ok = 1;

    for (i = 0; i <= 3; i++) {
        if (ok != 0 && (ok = in[i]) != 0)
            out[i] = in[i];
        else
            out[i] = 0;
    }
    out[4] = 0;
    return 0;
}

char *ident_key2str(int key, int *ext)
{
    ident_chars2str(ident_key2chars(key, ext), ident_buf);
    return ident_buf;
}

int ident_str2chars(char *s, char *out)
{
    int i;
    int ok = 1;

    for (i = 0; i <= 3; i++) {
        if (ok != 0 && (ok = s[i]) != 0)
            out[i] = s[i];
        else
            out[i] = 0;
    }
    return 0;
}

int ident_chars2key(unsigned int chars, int ext)
{
    int key = 0;
    char *in = (char *)&chars;
    int i;

    for (i = 0; i <= 3; i++) {
        int c = in[i];
        if (c == 0)
            break;
        if ((unsigned)(c - '0') <= 9)
            c -= 38;
        else if ((unsigned)(c - 'A') <= 25)
            c -= 45;
        else
            c = (c == '_') ? 9 : 8;
        key |= (c & 63) << (i * 6);
    }
    return key | (ext << 24);
}
