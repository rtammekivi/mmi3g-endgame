/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_spu_fld {
    int p0;
    int p4;
    int field;
};

struct hf_spu_surf {
    char pad0[16];
    unsigned char *buf;
    unsigned short width;
    unsigned short height;
    unsigned short stride;
    char pad1a[0xc4 - 0x1a];
    unsigned char *plane[2];
};

void hf_spu_blit2_8(hf_spu_surf *s, hf_spu_fld *f, const unsigned *pal, int x, int y, int dx, int dy, int w,
                    int rows) __asm__("FUN_08259e80");
void hf_spu_blit2_8(hf_spu_surf *s, hf_spu_fld *f, const unsigned *pal, int x, int y, int dx, int dy, int w,
                    int rows)
{
    unsigned char *src = s->plane[f->field];
    unsigned char *dst = s->buf;
    if (!dst)
        return;
    int so = y * 180 + (x >> 2);
    int d0 = dy * s->stride + dx;
    for (int r = 0; r < rows; r++) {
        int sub = x & 3;
        int n = w;
        int sp = so;
        int dp = d0;
        if (sub) {
            int k = 4 - sub;
            if (k > n)
                k = n;
            unsigned char b = src[sp] << (sub * 2);
            n -= k;
            sp++;
            while (k--) {
                dst[dp++] = pal[b >> 6];
                b <<= 2;
            }
        }
        while (n > 3) {
            unsigned char b = src[sp++];
            n -= 4;
            dst[dp++] = pal[b >> 6];
            dst[dp++] = pal[(b >> 4) & 3];
            dst[dp++] = pal[(b >> 2) & 3];
            dst[dp++] = pal[b & 3];
        }
        if (n) {
            unsigned char b = src[sp];
            while (n--) {
                dst[dp++] = pal[b >> 6];
                b <<= 2;
            }
        }
        so += 180;
        d0 += s->stride;
    }
}

void hf_spu_blit2_16(hf_spu_surf *s, hf_spu_fld *f, const unsigned *pal, int x, int y, int dx, int dy, int w,
                     int rows) __asm__("FUN_08259fe0");
void hf_spu_blit2_16(hf_spu_surf *s, hf_spu_fld *f, const unsigned *pal, int x, int y, int dx, int dy, int w,
                     int rows)
{
    unsigned char *src = s->plane[f->field];
    unsigned short *dst = (unsigned short *)s->buf;
    if (!dst)
        return;
    int so = y * 180 + (x >> 2);
    int d0 = dy * (s->stride >> 1) + dx;
    for (int r = 0; r < rows; r++) {
        int sub = x & 3;
        int n = w;
        int sp = so;
        int dp = d0;
        if (sub) {
            int k = 4 - sub;
            if (k > n)
                k = n;
            unsigned char b = src[sp] << (sub * 2);
            n -= k;
            sp++;
            while (__builtin_expect(k--, 1)) {
                dst[dp++] = pal[b >> 6];
                b <<= 2;
            }
        }
        while (n > 3) {
            unsigned char b = src[sp++];
            n -= 4;
            dst[dp++] = pal[b >> 6];
            dst[dp++] = pal[(b >> 4) & 3];
            dst[dp++] = pal[(b >> 2) & 3];
            dst[dp++] = pal[b & 3];
        }
        if (n) {
            unsigned char b = src[sp];
            while (n--) {
                dst[dp++] = pal[b >> 6];
                b <<= 2;
            }
        }
        so += 180;
        d0 += s->stride >> 1;
    }
}
