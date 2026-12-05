/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
struct NvMpaHdr {
    int x0;
    unsigned w;
    int x8;
    int xc;
    unsigned x10;
    int x14;
    unsigned x18;
    int pad1c[2];
};

struct nv_vbri {
    char tag[4];
    unsigned short version;
    unsigned short delay;
    unsigned short quality;
    unsigned bytes;
    unsigned frames;
    unsigned short toc_count;
    unsigned short scale;
    unsigned short entry_size;
    unsigned short frames_per;
    unsigned *toc;
};

int nv_mpa_vbri_seek(nv_vbri *v, NvMpaHdr *h, long long t, long long *out) __asm__("FUN_080f1920");

int nv_mpa_vbri_seek(nv_vbri *v, NvMpaHdr *h, long long t, long long *out)
{
    float ms = (float)t / 90.0f;
    float total = (float)v->frames * (float)h->x18 / (float)h->x10 * 1000.0f;
    float per = total / (float)(v->toc_count + 1);
    if (ms > total)
        ms = total;
    unsigned i = 0, seek = 0, fraction;
    float acc = 0.0f;
    while (acc <= ms) {
        seek += v->toc[i];
        acc += per;
        i++;
    }
    fraction = (unsigned)(((acc - ms) / per + 1.0f / (2.0f * (float)v->frames)) * (float)v->frames_per);
    seek -= (unsigned)((float)v->toc[i - 1] * (float)fraction / (float)v->frames_per);
    *out = seek;
    return 1;
}
