/* asmtree-cflags: -gcc=2.95 -O2 */
int FUN_080904a0(const unsigned char *buf, int len, int step, int pad)
{
    int pos = 0;
    int n = 0;

    while ((pos += pad * ((buf[pos + 2] >> 1) & 1) + step) <= len) {
        if (buf[0] != buf[pos] || buf[1] != buf[pos + 1])
            return -n;
        n++;
    }
    return n;
}

int FUN_08090520(const unsigned char *buf, int len)
{
    int pad = 1;
    int start = 24;
    int pos, i, pb;

    if ((buf[1] & 6) == 6)
        pad = 4;
    pb = (buf[2] >> 1) & 1;
    do {
        pos = 0;
        for (i = start; i < len; i++)
            if (buf[0] == buf[i] && buf[1] == buf[i + 1]) {
                pos = i;
                break;
            }
        start = pos + 1;
        pos -= pb;
        if (pos <= 0)
            break;
        if (FUN_080904a0(buf, len, pos, pad) > 1)
            return pos;
    } while (start <= 0xb43);
    return 0;
}
