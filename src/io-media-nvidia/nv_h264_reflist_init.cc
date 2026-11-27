/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_ref {
    int pic;
    int parity;
};

struct hf_sps {
    char p0[52];
    int num_ref_frames;
};

struct hf_rl_ctx {
    char p0[0x434];
    int slice_type;
    int p438;
    int p43c;
    int field_pic;
    int bottom;
    char p448[0x1628 - 0x448];
    hf_sps *sps;
};

typedef int (*hf_ref_cmp)(const void *, const void *);

extern "C" int hf_cmp_pn(const void *, const void *);
extern "C" int hf_cmp_fn(const void *, const void *);
extern "C" int hf_cmp_lt(const void *, const void *);
extern "C" int hf_cmp_ltf(const void *, const void *);
__asm__(".set hf_cmp_pn, FUN_08258b60 + 0xe0\n\t.set hf_cmp_fn, FUN_08258b60 + 0x120\n\t"
        ".set hf_cmp_lt, FUN_08258b60 + 0x240\n\t.set hf_cmp_ltf, FUN_08258b60 + 0x280");

extern "C" int hf_rl_short(hf_rl_ctx *c, hf_ref *l, int n, int lim, hf_ref_cmp cmp, int x) __asm__("FUN_08258e40");
extern "C" int hf_rl_long(hf_rl_ctx *c, hf_ref *l, int n, int lim, hf_ref_cmp cmp, int x) __asm__("FUN_08258f20");
extern "C" int hf_rl_fields(hf_rl_ctx *c, hf_ref *a, hf_ref *b, int na, int nb, hf_ref *out) __asm__("FUN_08258a20");
extern "C" int hf_rl_b(hf_rl_ctx *c, hf_ref *l, int which) __asm__("FUN_08258b60");

extern "C" void hf_rl_p_frame(hf_rl_ctx *c, hf_ref *l0) __asm__("FUN_08258700");
extern "C" void hf_rl_p_field(hf_rl_ctx *c, hf_ref *l0) __asm__("FUN_08258760");
extern "C" void hf_rl_b_frame(hf_rl_ctx *c, hf_ref *l0, hf_ref *l1) __asm__("FUN_08258800");
extern "C" void hf_rl_b_field(hf_rl_ctx *c, hf_ref *l0, hf_ref *l1) __asm__("FUN_082588a0");
extern "C" int hf_rl_init(hf_rl_ctx *c, hf_ref *l0, hf_ref *l1) __asm__("FUN_08258660");

int hf_rl_init(hf_rl_ctx *c, hf_ref *l0, hf_ref *l1)
{
    int i;

    for (i = 0; i < 33; i++) {
        l0[i].pic = -1;
        l0[i].parity = 0;
    }
    for (i = 0; i < 33; i++) {
        l1[i].pic = -1;
        l1[i].parity = 0;
    }
    if (c->slice_type == 0) {
        if (!c->field_pic)
            hf_rl_p_frame(c, l0);
        else
            hf_rl_p_field(c, l0);
    } else if (c->slice_type == 1) {
        if (!c->field_pic)
            hf_rl_b_frame(c, l0, l1);
        else
            hf_rl_b_field(c, l0, l1);
    }
    return 0;
}
