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
};

int hf_rl_ctx::pick(hf_ref *l, int n, int k, hf_ref *out)
{
    int par = bottom;
    int c = k;
    int j = 0;
    int i = 0;

    while ((i < n || j < n) && c < 32) {
        if (!par) {
            while (i < n && !dpb[l[i].pic].top)
                i++;
            if (i < n) {
                out[c].pic = l[i].pic;
                out[c].parity = 0;
                c++;
                i++;
            }
        } else {
            while (j < n && !dpb[l[j].pic].bot)
                j++;
            if (j < n) {
                out[c].pic = l[j].pic;
                out[c].parity = 1;
                c++;
                j++;
            }
        }
        par = !par;
    }
    return c;
}

extern "C" void FUN_08258a60(void) __attribute__((alias("_ZN9hf_rl_ctx4pickEP6hf_refiiS1_")));
