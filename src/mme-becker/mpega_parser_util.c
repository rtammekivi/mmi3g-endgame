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
