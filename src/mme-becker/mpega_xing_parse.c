struct mpega_xing {
    int id;
    int layer;
    int mode;
    int rate;
    int f10;
    int flags;
    int frames;
    int bytes;
    int scale;
    int info;
    unsigned char toc[100];
};

extern int mpega_rates[4] __asm__("d_081f6b4c");

unsigned int mpega_be32(unsigned char *p);

int mpega_xing_parse(struct mpega_xing *x, unsigned char *h, int len)
{
    int mpeg25 = h[0] == 0xff && (h[1] & 0xf0) == 0xe0;
    int sr;
    int i;

    x->flags = 0;
    if (len <= 0x95)
        goto fail;
    x->id = (h[1] >> 3) & 1;
    x->layer = 3 - ((h[1] & 6) >> 1);
    x->mode = (h[3] & 0xc0) >> 6;
    sr = (h[2] >> 2) & 3;
    if (x->id) {
        if (x->mode != 3)
            h += 36;
        else
            h += 21;
    } else {
        if (x->mode != 3)
            h += 21;
        else
            h += 13;
    }
    if (h[0] == 'X' && h[1] == 'i' && h[2] == 'n' && h[3] == 'g')
        ;
    else if (h[0] != 'I' || h[1] != 'n' || h[2] != 'f' || h[3] != 'o') {
fail:
        return 0;
    } else
        x->info = 1;
    h += 4;
    x->rate = mpega_rates[sr];
    if (x->id == 0) {
        if (mpeg25)
            x->rate >>= 2;
        else
            x->rate >>= 1;
    }
    x->flags = mpega_be32(h);
    h += 4;
    if (x->flags & 1) {
        x->frames = mpega_be32(h);
        h += 4;
    }
    if (x->flags & 2) {
        x->bytes = mpega_be32(h);
        h += 4;
    }
    if (x->flags & 4) {
        for (i = 0; i < 100; i++)
            x->toc[i] = h[i];
        h += 100;
    }
    x->scale = -1;
    if (x->flags & 8)
        x->scale = mpega_be32(h);
    return 1;
}
