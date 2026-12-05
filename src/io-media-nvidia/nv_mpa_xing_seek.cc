/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __divdi3=0x08045630 __divdi3_i4=0x08045630 __floatdidf=0x08045030 __fixunsdfdi=0x08045a98 */
struct NvMpaHdr {
    int x0;
    unsigned w;
    int x8;
    int xc;
    unsigned x10;
    int x14;
    int x18;
    int pad1c[2];
};

struct nv_xing {
    char tag[4];
    unsigned flags;
    unsigned frames;
    unsigned bytes;
    unsigned char toc[100];
    unsigned quality;
};

int nv_mpa_xing_seek(nv_xing *x, NvMpaHdr *h, long long t, unsigned long long size, unsigned long long *out) __asm__("FUN_080f1e20");

int nv_mpa_xing_seek(nv_xing *x, NvMpaHdr *h, long long t, unsigned long long size, unsigned long long *out)
{
    if (!(x->flags & 4))
        return 0;
    long long total = (long long)((unsigned long long)(x->frames * h->x18) * 90000u) / h->x10;
    if (t > total)
        return 0;
    if (t < 0)
        return 0;
    float pct = (float)(t * 100) / (float)total;
    unsigned i = (unsigned)pct;
    if (i > 99)
        i = 99;
    float fa = x->toc[i];
    float fb;
    if (i < 99)
        fb = x->toc[i + 1];
    else
        fb = 256.0f;
    float fx = fa + (fb - fa) * (pct - i);
    *out = (unsigned long long)(fx / 256.0 * size);
    return 1;
}
