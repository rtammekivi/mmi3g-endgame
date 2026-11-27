/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvCdAInfo {
    int type;
    int pad4;
    int rate;
    int ch;
    int freq;
    int bits;
    int pad24[8];
    int x56;
    int pad60[2];
    int x68;
};

struct NvCdSrc {
    char pad0[0xc0];
    int flags;
};

int nv_cd_src_get_ainfo(NvCdSrc *s, NvCdAInfo *a) __asm__("FUN_080f3fe0");
int nv_cd_src_get_ainfo(NvCdSrc *s, NvCdAInfo *a)
{
    a->type = 31;
    a->freq = 44100;
    a->bits = 16;
    a->ch = 2;
    a->rate = a->freq * a->bits * a->ch;
    a->x56 = 0;
    a->x68 = s->flags & 1;
    return 0;
}
