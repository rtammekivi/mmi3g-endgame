extern int ident_str2chars(char *s, char *out);
extern int ident_chars2key(unsigned int chars, int ext);

int ident_str2key(char *s, int ext)
{
    unsigned int w;

    ident_str2chars(s, (char *)&w);
    return ident_chars2key(w, ext);
}
