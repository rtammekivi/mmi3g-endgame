struct mpega_priv {
    char pad[0xb4];
    void (*close_cb)(void);
};

struct mpega_filter {
    char pad[0x10];
    struct mpega_priv *priv;
};

void mpega_close_cb(struct mpega_filter *f)
{
    if (f->priv->close_cb)
        f->priv->close_cb();
}

unsigned int mpega_be32(unsigned char *p)
{
    return (((p[0] << 8 | p[1]) << 8 | p[2]) << 8 | p[3]);
}

#define SWAP16(p) \
    (*(unsigned short *)(p) = (((*(unsigned short *)(p) >> 8) & 0xff) | \
                               ((*(unsigned short *)(p) & 0xff) << 8)))

void mpega_utf16_to_utf8(const unsigned char *src, char *dst, int len, int le)
{
    unsigned short c;

    if (!src || !dst)
        return;

    while (len > 1) {
        c = src[1] << 8;
        c |= src[0];
        if (!le)
            SWAP16(&c);
        src += 2;
        if (c & 0xf800) {
            *dst++ = 0xe0 | ((c & 0xf000) >> 12);
            *dst++ = 0x80 | ((c & 0x0fc0) >> 6);
            *dst++ = 0x80 | (c & 0x3f);
        } else if (c & 0x0780) {
            *dst++ = 0xc0 | ((c & 0x07c0) >> 6);
            *dst++ = 0x80 | (c & 0x3f);
        } else {
            *dst++ = c;
        }
        len -= 2;
    }
    *dst = 0;
}
