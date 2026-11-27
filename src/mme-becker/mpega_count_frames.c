struct mpega_b2 {
    unsigned char priv : 1;
    unsigned char padding : 1;
};

int mpega_count_frames(char *h, int len, int size, int pad)
{
    int off = 0, n = 0;

    while ((off += pad * ((struct mpega_b2 *)&h[off + 2])->padding + size) <= len) {
        if (h[0] != h[off] || h[1] != h[off + 1])
            return -n;
        n++;
    }
    return n;
}
