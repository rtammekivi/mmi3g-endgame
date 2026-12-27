/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_ref {
    int pic;
    int parity;
};

struct hf_pic {
    char p0[52];
    int poc;
};

struct hf_dpb_pic {
    int used;
    int p04[5];
    int top;
    int bot;
    int non_existing;
    int p24;
    int lt_frame_idx;
    int p2c[2];
    int poc;
    int frame_num_wrap;
    int pic_num;
    int p40;
    int lt_pic_num;
    int p48[4];
};

struct hf_rl_ctx;
typedef int (hf_rl_ctx::*hf_ref_key)(int, int *);

struct hf_rl_ctx {
    int p0[3];
    int all_refs;
    char p10[0x444 - 0x10];
    int bottom;
    char p448[0x104c - 0x448];
    int dpb_size;
    hf_dpb_pic dpb[17];
    hf_pic *cur;

    int fields(hf_ref *a, hf_ref *b, int na, int nb, hf_ref *out);
    int pick(hf_ref *l, int n, int k, hf_ref *out);
    int b_list(hf_ref *l, int which);
    int key_pn(int i, int *v);
    int key_fn(int i, int *v);
    int key_poc(int i, int *v);
    int key_pocf(int i, int *v);
    int key_lt(int i, int *v);
    int key_ltf(int i, int *v);
    int add_desc(hf_ref *l, int n, int lim, hf_ref_key key);
    int add_asc(hf_ref *l, int n, int lim, hf_ref_key key);
    void b_field(hf_ref *l0, hf_ref *l1);
};

void hf_rl_ctx::b_field(hf_ref *l0, hf_ref *l1)
{
    hf_ref tmp0[32];
    hf_ref tmp1[32];
    hf_ref tmp2[32];

    int na = add_desc(tmp0, 0, cur->poc + 1, &hf_rl_ctx::key_pocf);
    na = add_asc(tmp0, na, cur->poc, &hf_rl_ctx::key_pocf);
    int nb = add_asc(tmp1, 0, cur->poc, &hf_rl_ctx::key_pocf);
    nb = add_desc(tmp1, nb, cur->poc + 1, &hf_rl_ctx::key_pocf);
    int nl = add_asc(tmp2, 0, 0x80000000, &hf_rl_ctx::key_ltf);
    na = fields(tmp0, tmp2, na, nl, l0);
    nb = fields(tmp1, tmp2, nb, nl, l1);
    if (nb > 1 && na == nb) {
        int i;

        for (i = 0; i < nb; i++)
            if (l0[i].pic != l1[i].pic || l0[i].parity != l1[i].parity)
                break;
        if (i == nb) {
            int t = l1[0].pic;

            l1[0].pic = l1[1].pic;
            l1[1].pic = t;
            t = l1[0].parity;
            l1[0].parity = l1[1].parity;
            l1[1].parity = t;
        }
    }
}

__asm__(".set _ZN9hf_rl_ctx8add_descEP6hf_refiiMS_FiiPiE, FUN_08258e40\n\t"
        ".set _ZN9hf_rl_ctx7add_ascEP6hf_refiiMS_FiiPiE, FUN_08258f20");
extern "C" void FUN_082588a0(void) __attribute__((alias("_ZN9hf_rl_ctx7b_fieldEP6hf_refS1_")));
