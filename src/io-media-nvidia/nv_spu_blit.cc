/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hg_bent {
    char pad0[8];
    int buf;
};

struct hg_br {
    char pad0[16];
    unsigned *dst;
    char pad20[4];
    unsigned short stride;
    char pad26[0xc4 - 26];
    unsigned char *bufs[8];
};

void hg_blit_2bpp(hg_br *r, hg_bent *e, unsigned *pal, int x, int y, int dx, int dy, int w, int h) __asm__("FUN_0825a160");
void hg_blit_2bpp(hg_br *r, hg_bent *e, unsigned *pal, int x, int y, int dx, int dy, int w, int h)
{
    unsigned char *src = r->bufs[e->buf];
    unsigned *dst;
    if (!(dst = r->dst))
        return;
    int s = y * 180 + (x >> 2);
    int d = dy * (r->stride >> 2) + dx;
    for (int j = 0; j < h; j++) {
        int n = w;
        int si = s;
        int di = d;
        int sh = x & 3;
        unsigned char b;
        if (sh) {
            int k = 4 - sh;
            if (k > n)
                k = n;
            b = src[si++] << (sh * 2);
            n -= k;
            while (k--) {
                dst[di++] = pal[b >> 6];
                b <<= 2;
            }
        }
        while (n > 3) {
            b = src[si++];
            n -= 4;
            dst[di++] = pal[b >> 6];
            dst[di++] = pal[(b >> 4) & 3];
            dst[di++] = pal[(b >> 2) & 3];
            dst[di++] = pal[b & 3];
        }
        if (n) {
            b = src[si];
            while (n--) {
                dst[di++] = pal[b >> 6];
                b <<= 2;
            }
        }
        s += 180;
        d += r->stride >> 2;
    }
}
