/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hg_bent {
    char pad0[8];
    int buf;
    char pad12[24 - 12];
    unsigned short stride;
};

struct hg_br {
    char pad0[16];
    unsigned *dst;
    char pad20[0xc4 - 20];
    unsigned char *bufs[8];
};

void hg_blit_2bpp(hg_br *r, hg_bent *e, unsigned *pal, int x, int y, int dx, int dy, int w, int h) __asm__("FUN_0825a160");
void hg_blit_2bpp(hg_br *r, hg_bent *e, unsigned *pal, int x, int y, int dx, int dy, int w, int h)
{
    unsigned char *src = r->bufs[e->buf];
    unsigned *dst;
    if (!(dst = r->dst))
        return;
    unsigned short *st = &e->stride;
    int s = y * 180 + (x >> 2);
    int d = (*st >> 2) * dy + dx;
    for (int j = 0; j < h; j++) {
        int n = w;
        int si = s;
        int di = d;
        int sh = x & 3;
        if (sh) {
            int k = 4 - sh;
            if (k > n)
                k = n;
            unsigned char b = src[si] << (sh * 2);
            n -= k;
            si++;
            while (k--) {
                dst[di++] = pal[b >> 6];
                b <<= 2;
            }
        }
        while (n > 3) {
            unsigned char b = src[si++];
            n -= 4;
            dst[di++] = pal[b >> 6];
            dst[di++] = pal[(b >> 4) & 3];
            dst[di++] = pal[(b >> 2) & 3];
            dst[di++] = pal[b & 3];
        }
        if (n) {
            unsigned char b = src[si];
            while (n--) {
                dst[di++] = pal[b >> 6];
                b <<= 2;
            }
        }
        s += 180;
        d += e->stride >> 2;
    }
}
