extern void *internStarRec_PAL_realloc(void *p, unsigned int n);

int StarRec_UniConv_HangulDecomposition(unsigned char *in, unsigned char **buf, unsigned int *size, unsigned char **out)
{
    unsigned char *p;
    unsigned char *o;
    int found = 0;
    unsigned int need;
    unsigned int grown;

    for (p = in; *p != 0; p++)
        found = found || (unsigned char)(*p + 22) <= 3;
    if (!found) {
        *out = in;
        return 0;
    }
    need = (p - in) * 3 + 1;
    if (need > *size) {
        unsigned char *q;

        grown = need * 5 / 4 + 20;
        q = internStarRec_PAL_realloc(*buf, grown);
        if (q == 0)
            return 1296;
        *size = grown;
        *buf = q;
    }
    o = *buf;
    p = in;
    while (*p != 0) {
        if ((unsigned char)(*p + 22) <= 3) {
            int s = ((*p & 15) << 12 | (p[1] & 63) << 6 | (p[2] & 63)) - 0xac00;

            if ((unsigned int)s <= 0x2ba3) {
                int l = 0x1100 + s / 588;
                int m = 0x1161 + s % 588 / 28;
                int t = 0x11a7 + s % 28;

                *o++ = l >> 12 | 0xe0;
                *o++ = (l >> 6 & 63) | 0x80;
                *o++ = (l & 63) | 0x80;
                *o++ = m >> 12 | 0xe0;
                *o++ = (m >> 6 & 63) | 0x80;
                *o++ = (m & 63) | 0x80;
                if (t != 0x11a7) {
                    *o++ = t >> 12 | 0xe0;
                    *o++ = (t >> 6 & 63) | 0x80;
                    *o++ = (t & 63) | 0x80;
                }
                p += 3;
            } else {
                *o++ = *p++;
                *o++ = *p++;
                *o++ = *p++;
            }
        } else
            *o++ = *p++;
    }
    *o = 0;
    *out = *buf;
    return 0;
}
