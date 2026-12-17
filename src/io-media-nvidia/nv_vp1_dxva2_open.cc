/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *, int, unsigned int);

#pragma pack(push, 1)
union hp_entry {
    struct {
        unsigned char idx : 7;
        unsigned char flag : 1;
    };
    unsigned char b;
};

struct hp_params {
    unsigned short width;
    unsigned short height;
    hp_entry cur;
    unsigned char num_ref_frames;
    unsigned short field_pic : 1;
    unsigned short mbaff : 1;
    unsigned short residual_colour : 1;
    unsigned short sp_for_switch : 1;
    unsigned short chroma_format : 2;
    unsigned short ref_pic : 1;
    unsigned short constrained_intra : 1;
    unsigned short weighted_pred : 1;
    unsigned short weighted_bipred : 2;
    unsigned short mbs_consecutive : 1;
    unsigned short frame_mbs_only : 1;
    unsigned short transform_8x8 : 1;
    unsigned short min_luma_bipred : 1;
    unsigned short intra_pic : 1;
    unsigned char bit_depth_luma;
    unsigned char bit_depth_chroma;
    unsigned short reserved;
    unsigned status;
    hp_entry refs[16];
    int cur_poc[2];
    int poc[16][2];
    signed char qs;
    signed char cqp;
    signed char cqp2;
};
#pragma pack(pop)

struct hp_desc {
    int f0, f4, f8, f12, f16;
};

struct hp_dev {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int submit(hp_desc *d);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int lock(int type, void *buf, unsigned *size);
};

struct hp_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int handle();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual int poc(int i, int bottom);
    virtual int top_poc(int i);
    virtual int bottom_poc(int i);
    virtual void v21();
    virtual int used(int i);
    virtual void v23();
    virtual int long_term(int i);
};

struct hp_ctx {
    char pad0[40];
    int bit_depth_luma;
    int bit_depth_chroma;
    char pad48[0x570 - 48];
    int num_ref_frames;
    int pad574;
    int mbs;
    int w;
    int frame;
    int h;
};

struct hp_pps {
    char pad0[144];
    int weighted_pred;
    int weighted_bipred;
    int pad152;
    int qs;
    int cqp;
    int pad164;
    int constrained_intra;
    int pad172;
    int transform_8x8;
    char pad180[0x1d8 - 180];
    int cqp2;
};

struct hp_fmt {
    char pad0[20];
    int field;
    int bottom;
    char pad28[76 - 28];
    int sp_for_switch;
    char pad80[0xc14 - 80];
    int ref_pic;
};

struct hp_dxva2 {
    virtual void v0();
    int m4;
    char pad8[20 - 8];
    int m20;
    int m24;
    int m28;
    char pad32[124 - 32];
    hp_dev *dev;

    int open(hp_src *src, hp_ctx *ctx, hp_pps *pps, hp_fmt *fmt) __asm__("FUN_0824e180");
};

typedef int (*hp_fn1)(hp_src *, int);
#define HP_VCALL(reg, o, slot, a) ({ register void **vt_ __asm__(reg) = *(void ***)(o); ((hp_fn1)vt_[slot])((o), (a)); })

static inline bool hp_st(hp_src *s, int i)
{
    return s->long_term(i) == 0;
}

int hp_dxva2::open(hp_src *src, hp_ctx *const ctx, hp_pps *pps, hp_fmt *fmt)
{
    m4++;
    hp_params *pp;
    unsigned size = 0;
    int r = dev->lock(0, &pp, &size);
    if (r < 0 || __builtin_expect(size < 0x410, 1))
        return r;
    m28 = pps->weighted_pred != 0;
    memset(pp, 0, 0x410);
    pp->width = ctx->mbs;
    pp->height = (ctx->w + 1) * (2 - ctx->frame) - 1;
    pp->cur.idx = src->handle();
    pp->cur.flag = fmt->field ? fmt->bottom ? 1 : 0 : 0;
    pp->num_ref_frames = ctx->num_ref_frames;
    pp->field_pic = fmt->field != 0;
    pp->mbaff = ctx->h && !fmt->field ? 1 : 0;
    pp->residual_colour = 0;
    pp->sp_for_switch = fmt->sp_for_switch != 0;
    pp->chroma_format = 1;
    pp->ref_pic = fmt->ref_pic != 0;
    pp->constrained_intra = pps->constrained_intra != 0;
    pp->weighted_pred = pps->weighted_pred != 0;
    pp->weighted_bipred = pps->weighted_bipred;
    pp->mbs_consecutive = 1;
    pp->frame_mbs_only = ctx->frame != 0;
    pp->transform_8x8 = pps->transform_8x8 != 0;
    pp->min_luma_bipred = 0;
    pp->bit_depth_luma = ctx->bit_depth_luma;
    pp->bit_depth_chroma = ctx->bit_depth_chroma;
    pp->status = m20 % 256;
    pp->qs = pps->qs;
    pp->cqp = pps->cqp;
    pp->cqp2 = pps->cqp2;
    for (int i = 0; i < 16; i++) {
        pp->refs[i].b = 0xff;
        if ((pp->field_pic || i != pp->cur.idx) && src->used(i)) {
            pp->refs[i].idx = src->used(i) ? i : 127;
            pp->refs[i].flag = !hp_st(src, i);
            pp->poc[i][0] = src->poc(i, 0);
            pp->poc[i][1] = src->poc(i, 1);
        }
    }
    if (pp->field_pic) {
        if (pp->cur.flag) {
            pp->cur_poc[0] = 0;
        } else {
            pp->cur_poc[0] = src->top_poc(pp->cur.idx);
            pp->cur_poc[1] = 0;
            goto done;
        }
    } else {
        int zz;
        __asm__ ("" : "=z" (zz));
        int idx = pp->cur.idx;
        pp->cur_poc[0] = ({ register void **vt_ __asm__("r2") = *(void ***)(src); hp_src *s_ = src; __asm__ ("" : "+r" (s_) : "z" (zz)); ((hp_fn1)vt_[19])(s_, idx); });
    }
    pp->cur_poc[1] = src->bottom_poc(pp->cur.idx);
done:
    hp_desc d = {0, 0, 0, 0, 0};
    d.f0 = pp->cur.idx;
    return dev->submit(&d);
}
