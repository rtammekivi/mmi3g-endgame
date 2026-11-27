/* asmtree-cflags: -gcc=2.95 -O2 */
int FUN_0808f780(const char *) __asm__("FUN_0808f780");
int FUN_08090520(const char *, int) __asm__("FUN_08090520");

struct mpa_hdr {
    int sync;
    int id;
    int layer;
    int prot;
    int bitrate;
    int rate;
    int pad;
    int priv;
    int mode;
    int modeext;
    int copy;
    int orig;
    int emph;
};

int FUN_08090600(const char *buf, int len, int *out, const char *ref)
{
    struct mpa_hdr h;
    int found = 0;
    int i, n, m;
    const char *p, *q;

    if (!buf)
        return 22;
    len -= 4;
    for (i = 0; i <= len; i++) {
        p = buf + i;
        if ((unsigned char)p[0] != 0xff)
            continue;
        if ((p[1] & 0xf0) != 0xf0 && ((p[1] & 0xf8) != 0xe0 || (p[1] & 6) != 2))
            continue;
        h.id = (p[1] >> 3) & 1;
        h.layer = (p[1] & 6) >> 1;
        h.prot = p[1] & 1;
        h.pad = (p[2] >> 1) & 1;
        h.bitrate = (p[2] & 0xf0) >> 4;
        h.rate = (p[2] & 12) >> 2;
        h.priv = p[2] & 1;
        h.mode = (unsigned char)(p[3] & 0xc0) >> 6;
        h.copy = (p[3] >> 3) & 1;
        h.modeext = (p[3] & 0x30) >> 4;
        h.orig = (p[3] >> 2) & 1;
        h.emph = p[3] & 3;
        if (h.bitrate == 15 || h.rate == 3 || h.emph == 2 || h.layer <= 0 || h.layer > 3)
            continue;
        n = FUN_0808f780(p);
        if (n && i + n + 4 <= len) {
            m = len - (i + n);
            if (m > n + 4)
                m = n + 4;
            q = buf + i + n;
            if (p[0] != q[0])
                continue;
            if ((q[1] & 0xfe) != (p[1] & 0xfe))
                continue;
            if ((p[3] & 15) != (q[3] & 15))
                continue;
            if (FUN_08090600(q, m, &found, ref))
                continue;
            if (found)
                continue;
        } else if (!n) {
            if (h.bitrate)
                continue;
            if (FUN_08090520(p, len - i) <= 1)
                continue;
        } else if (ref) {
            if (p[0] != ref[0])
                continue;
            if ((p[1] & 0xfe) != (ref[1] & 0xfe))
                continue;
            if ((ref[3] & 15) != (p[3] & 15))
                continue;
        }
        if (out)
            *out = i;
        return 0;
    }
    return -1;
}
