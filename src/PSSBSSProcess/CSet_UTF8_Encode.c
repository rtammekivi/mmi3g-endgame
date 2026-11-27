/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Encode(unsigned int cp, char *out)
{
    unsigned int mask = 0xff;
    unsigned int lead;
    int shift;

    if (out == 0)
        return 3;
    if (cp <= 0x7f) {
        lead = 0;
        shift = 0;
    } else if (cp <= 0x7ff) {
        lead = 0xc0;
        shift = 6;
    } else if (cp <= 0xffff) {
        lead = 0xe0;
        shift = 12;
    } else if (cp <= 0x1fffff) {
        lead = 0xf0;
        shift = 18;
    } else
        return 1;
    while (shift >= 0) {
        if (out != 0)
            *out++ = lead | (mask & (cp >> shift));
        lead = 0x80;
        shift -= 6;
        mask = 0x3f;
    }
    *out = 0;
    return 0;
}
