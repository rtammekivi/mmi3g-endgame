static char ident_buf[8];

extern unsigned int ident_key2chars(int key, int *ext);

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
