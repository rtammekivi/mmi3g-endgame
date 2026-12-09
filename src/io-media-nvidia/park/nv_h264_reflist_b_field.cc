/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_ref {
    int pic;
    int parity;
};

struct hf_sps {
    char p0[52];
    int poc;
};

struct hf_rl_ctx;
typedef int (hf_rl_ctx::*hf_ref_cmp)(const void *, const void *);

struct hf_rl_ctx {
    char p0[0x434];
    int slice_type;
    int p438;
    int p43c;
    int field_pic;
    int bottom;
    char p448[0x1628 - 0x448];
    hf_sps *sps;

    int cmp_pn(const void *, const void *);
    int cmp_fn(const void *, const void *);
    int cmp_lt(const void *, const void *);
    int cmp_ltf(const void *, const void *);
    int cmp_poc(const void *, const void *);
    int add_short(hf_ref *l, int n, int lim, hf_ref_cmp cmp);
    int add_long(hf_ref *l, int n, int lim, hf_ref_cmp cmp);
    int fields(hf_ref *a, hf_ref *b, int na, int nb, hf_ref *out);
    int b_list(hf_ref *l, int which);
    void p_frame(hf_ref *l0);
    void p_field(hf_ref *l0);
    void b_frame(hf_ref *l0, hf_ref *l1);
    void b_field(hf_ref *l0, hf_ref *l1);
};

__asm__(".set _ZN9hf_rl_ctx6cmp_pnEPKvS1_, FUN_08258b60 + 0xe0\n\t.set _ZN9hf_rl_ctx6cmp_fnEPKvS1_, FUN_08258b60 + 0x120\n\t"
        ".set _ZN9hf_rl_ctx6cmp_ltEPKvS1_, FUN_08258b60 + 0x240\n\t.set _ZN9hf_rl_ctx7cmp_ltfEPKvS1_, FUN_08258b60 + 0x280\n\t.set _ZN9hf_rl_ctx7cmp_pocEPKvS1_, FUN_08258b60 + 0x1e0\n\t"
        ".set _ZN9hf_rl_ctx9add_shortEP6hf_refiiMS_FiPKvS3_E, FUN_08258e40\n\t"
        ".set _ZN9hf_rl_ctx8add_longEP6hf_refiiMS_FiPKvS3_E, FUN_08258f20\n\t"
        ".set _ZN9hf_rl_ctx6fieldsEP6hf_refS1_iiS1_, FUN_08258a20\n\t"
        ".set _ZN9hf_rl_ctx6b_listEP6hf_refi, FUN_08258b60");

void hf_rl_ctx::b_field(hf_ref *l0, hf_ref *l1)
{
    hf_ref tmp0[32];
    hf_ref tmp1[32];
    hf_ref tmp2[32];
    int na = add_short(tmp0, 0, sps->poc + 1, &hf_rl_ctx::cmp_poc);
    na = add_long(tmp0, na, sps->poc, &hf_rl_ctx::cmp_poc);
    int nb = add_long(tmp1, 0, sps->poc, &hf_rl_ctx::cmp_poc);
    nb = add_short(tmp1, nb, sps->poc + 1, &hf_rl_ctx::cmp_poc);
    register __typeof__(0x80000000) k_0x80000000 __asm__("r7") = 0x80000000;
    int nl = add_long(tmp2, 0, k_0x80000000, &hf_rl_ctx::cmp_ltf);
    int n0 = fields(tmp0, tmp2, na, nl, l0);
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    int n1 = fields(tmp1, tmp2, nb, nl, l1);
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    if (n1 > 1 && n0 == n1) {
        int i;
        for (i = 0; i < n1; i++)
            if (l0[i].pic != l1[i].pic || l0[i].parity != l1[i].parity)
                break;
        if (i == n1) {
            hf_ref t = l1[0];
            l1[0] = l1[1];
            l1[1] = t;
        }
    }
}

extern "C" void FUN_082588a0(void) __attribute__((alias("_ZN9hf_rl_ctx7b_fieldEP6hf_refS1_")));
