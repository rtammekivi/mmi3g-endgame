int UTF8_Decode(const char **pos, unsigned int *code)
{
    unsigned int mask;
    unsigned int min;
    int len;
    signed char c;

    *code = 0;
    c = **pos;
    if (c >= 0) {
        mask = 0x7f;
        len = 1;
        min = 0;
    } else if ((unsigned char)c <= 0xdf) {
        mask = 0x1f;
        len = 2;
        min = 0x80;
    } else if ((unsigned char)c <= 0xef) {
        mask = 0x0f;
        len = 3;
        min = 0x800;
    } else {
        mask = 0x07;
        len = 4;
        min = 0x10000;
    }
    while (--len != -1) {
        const char *p = *pos;
        if (((unsigned char)*p & ~mask) != ((mask * 2) ^ 0xfe))
            return 0;
        *code <<= 6;
        *code += mask & *p++;
        *pos = p;
        mask = 0x3f;
    }
    return *code >= min;
}

int UTF8_Code(unsigned int code, char **out, int *avail)
{
    unsigned char mask = 0xff;
    int shift;
    unsigned char lead;
    char *start;

    if (out == 0 || *out == 0 || *avail <= 0)
        return 0x501;
    start = *out;
    lead = 0;
    shift = 0;
    if (code > 0x7f) {
        lead = 0xc0;
        shift = 6;
        if (code > 0x7ff) {
            lead += 0x20;
            shift = 12;
            if (code > 0xffff) {
                lead += 0x10;
                shift = 18;
                if (code > 0x1fffff)
                    return 0x583;
            }
        }
    }
    for (; shift >= 0; shift -= 6) {
        if (--*avail == -1) {
            *start = 0;
            return 0x581;
        }
        *(*out)++ = lead | (mask & (code >> shift));
        lead = 0x80;
        mask = 0x3f;
    }
    return 0;
}

int UTF8_Code_Size(unsigned int code, int *size)
{
    int v;

    if (code <= 0x7f)
        v = *size + 1;
    else if (code <= 0x7ff)
        v = *size + 2;
    else if (code <= 0xffff)
        v = *size + 3;
    else if (code <= 0x1fffff)
        v = *size + 4;
    else
        return 0x583;
    *size = v;
    return 0;
}
