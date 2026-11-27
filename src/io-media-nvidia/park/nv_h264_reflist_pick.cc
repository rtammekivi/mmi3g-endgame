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

int hf_rl_ctx::fields(hf_ref *a, hf_ref *b, int na, int nb, hf_ref *out)
{
    int n = pick(a, na, 0, out);
    return pick(b, nb, n, out);
}

int hf_rl_ctx::pick(hf_ref *l, int n, int k, hf_ref *out)
{
    int j = 0;
    int i = 0;
    int par = bottom;
    int c = k;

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

int hf_rl_ctx::b_list(hf_ref *l, int which)
{
    int n;

    if (!which) {
        n = add_desc(l, 0, cur->poc, &hf_rl_ctx::key_poc);
        n = add_asc(l, n, cur->poc, &hf_rl_ctx::key_poc);
    } else {
        n = add_asc(l, 0, cur->poc, &hf_rl_ctx::key_poc);
        n = add_desc(l, n, cur->poc, &hf_rl_ctx::key_poc);
    }
    return add_asc(l, n, 0x80000000, &hf_rl_ctx::key_lt);
}

int hf_rl_ctx::key_pn(int i, int *v)
{
    *v = dpb[i].pic_num;
    return dpb[i].top == 1 && dpb[i].bot == 1;
}

int hf_rl_ctx::key_fn(int i, int *v)
{
    *v = dpb[i].frame_num_wrap;
    return dpb[i].top == 1 || dpb[i].bot == 1;
}

int hf_rl_ctx::key_poc(int i, int *v)
{
    *v = dpb[i].poc;
    return (all_refs || !dpb[i].non_existing) && dpb[i].top == 1 && dpb[i].bot == 1;
}

int hf_rl_ctx::key_pocf(int i, int *v)
{
    *v = dpb[i].poc;
    return (all_refs || !dpb[i].non_existing) && (dpb[i].top == 1 || dpb[i].bot == 1);
}

int hf_rl_ctx::key_lt(int i, int *v)
{
    *v = dpb[i].lt_pic_num;
    return dpb[i].top == 2 && dpb[i].bot == 2;
}

int hf_rl_ctx::key_ltf(int i, int *v)
{
    *v = dpb[i].lt_frame_idx;
    return dpb[i].top == 2 || dpb[i].bot == 2;
}

int hf_rl_ctx::add_desc(hf_ref *l, int n, int lim, hf_ref_key key)
{
    while (n < 32) {
        int best = 0x80000000;
        int bi = -1;
        for (int i = 0; i < dpb_size; i++) {
            if (dpb[i].used) {
                int v;
                if ((this->*key)(i, &v) && v > best && v < lim) {
                    bi = i;
                    best = v;
                }
            }
        }
        if (bi < 0)
            break;
        l[n].pic = bi;
        l[n].parity = 0;
        n++;
        lim = best;
    }
    return n;
}

int hf_rl_ctx::add_asc(hf_ref *l, int n, int lim, hf_ref_key key)
{
    while (n < 32) {
        int best = 0x7fffffff;
        int bi = -1;
        for (int i = 0; i < dpb_size; i++) {
            if (dpb[i].used) {
                int v;
                if ((this->*key)(i, &v) && v < best && v > lim) {
                    bi = i;
                    best = v;
                }
            }
        }
        if (bi < 0)
            break;
        l[n].pic = bi;
        l[n].parity = 0;
        n++;
        lim = best;
    }
    return n;
}

extern "C" void FUN_08258a20(void) __attribute__((alias("_ZN9hf_rl_ctx6fieldsEP6hf_refS1_iiS1_")));
extern "C" void FUN_08258a60(void) __attribute__((alias("_ZN9hf_rl_ctx4pickEP6hf_refiiS1_")));
extern "C" void FUN_08258b60(void) __attribute__((alias("_ZN9hf_rl_ctx6b_listEP6hf_refi")));
extern "C" void FUN_08258e40(void) __attribute__((alias("_ZN9hf_rl_ctx8add_descEP6hf_refiiMS_FiiPiE")));
extern "C" void FUN_08258f20(void) __attribute__((alias("_ZN9hf_rl_ctx7add_ascEP6hf_refiiMS_FiiPiE")));
