/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvAudFmt {
    unsigned rate;
    int x4;
    int x8;
};

struct NvAud {
    void *vt;
    char pad4[0x138];
    NvAudFmt fmt;
};

struct NvAudAInfo {
    int type;
    int pad4;
    unsigned x8;
    int x12;
    int x16;
    int x20;
};

int nv_aud_src_get_vinfo(NvAud *s, void *v) __asm__("FUN_080f2b40");
int nv_aud_src_get_vinfo(NvAud *s, void *v)
{
    return 1;
}

int nv_aud_src_get_ainfo(NvAud *s, NvAudAInfo *a) __asm__("FUN_080f2b60");
int nv_aud_src_get_ainfo(NvAud *s, NvAudAInfo *a)
{
    a->type = 30;
    a->x8 = s->fmt.rate;
    a->x20 = 16;
    a->x12 = s->fmt.x4;
    a->x16 = s->fmt.x8;
    return 0;
}
