/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvMpaHdr {
    int x0;
    unsigned w;
    int x8;
    int xc;
    unsigned x10;
};

struct NvMpaAInfo {
    int type;
    int x4;
    int x8;
    int x12;
    int x16;
    int x20;
};

struct NvMpaSrc {
    void *vt;
    char pad4[0x170];
    NvMpaHdr hdr;
};

int nv_mpa_src_one(NvMpaSrc *s) __asm__("FUN_080ef620");
int nv_mpa_src_one(NvMpaSrc *s)
{
    return 1;
}

int nv_mpa_src_get_ainfo(NvMpaSrc *s, NvMpaAInfo *a) __asm__("FUN_080ef640");
int nv_mpa_src_get_ainfo(NvMpaSrc *s, NvMpaAInfo *a)
{
    a->type = 1;
    a->x8 = 0;
    a->x20 = 16;
    a->x12 = s->hdr.xc;
    a->x16 = s->hdr.x10;
    return 0;
}
