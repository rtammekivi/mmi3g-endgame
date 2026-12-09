extern void *internStarRec_PAL_malloc(unsigned int size);
extern void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n);

int UTF8_Char_To_String_Malloc(const char *s, char **out)
{
    int len = 0;
    unsigned char c;

    if (s == 0 || out == 0)
        return 0x501;
    c = *s;
    do {
        if (c == 0)
            break;
        len++;
    } while (((unsigned char)s[len] & 0xc0) == 0x80);
    *out = internStarRec_PAL_malloc(len + 1);
    if (*out == 0)
        return 0x510;
    StarRec_PAL_memcpy(*out, s, len);
    (*out)[len] = 0;
    return 0;
}
