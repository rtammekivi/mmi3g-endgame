extern void *internStarRec_PAL_realloc(void *p, unsigned int n);

int StarRec_UniConv_HangulDecomposition_UCS2(unsigned short *in, int n, unsigned short **buf, unsigned int *size, unsigned short **out, int *outlen)
{
    int i;
    unsigned int need;
    unsigned int grown;
    unsigned short *o;

    for (i = 0; i < n; i++) {
        if ((unsigned short)(in[i] + 0x5400) <= 0x2ba3)
            goto convert;
    }
    *out = in;
    *outlen = n;
    return 0;
convert:
    need = n * 6;
    if (need > *size) {
        unsigned short *p;

        grown = need * 5 / 4 + 20;
        p = internStarRec_PAL_realloc(*buf, grown);
        if (p == 0)
            return 1296;
        *buf = p;
        *size = grown;
    }
    o = *buf;
    for (i = 0; i < n; i++) {
        if ((unsigned short)(in[i] + 0x5400) <= 0x2ba3) {
            int s = in[i] - 0xac00;
            int l = 0x1100 + s / 588;
            int m = 0x1161 + s % 588 / 28;
            int t = 0x11a7 + s % 28;

            *o++ = l;
            *o++ = m;
            if (t != 0x11a7)
                *o++ = t;
        } else
            *o++ = in[i];
    }
    i = o - *buf;
    *out = *buf;
    *outlen = i;
    return 0;
}
