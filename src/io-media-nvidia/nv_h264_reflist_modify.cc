/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_ref {
    int pic;
    int parity;
};

struct hf_dpb_pic {
    int used;
    int p04[5];
    int top;
    int bot;
    int p20[7];
    int pic_num;
    int pic_num_bot;
    int lt_pic_num;
    int lt_pic_num_bot;
    int p4c[3];
};

struct hf_rl_ctx {
    char p0[0x104c];
    int dpb_size;
    hf_dpb_pic dpb[17];

    void reorder_short(hf_ref *l, int idx, int n, int pic_num);
    void reorder_long(hf_ref *l, int idx, int n, int lt_pic_num);
};

void hf_rl_ctx::reorder_short(hf_ref *l, int idx, int n, int pic_num)
{
    int i;
    int par = 0;
    int k;

    for (i = 0; i < dpb_size; i++) {
        if (dpb[i].used) {
            if (dpb[i].top == 1 && dpb[i].pic_num == pic_num) {
                par = 0;
                break;
            }
            if (dpb[i].bot == 1 && dpb[i].pic_num_bot == pic_num) {
                par = 1;
                break;
            }
        }
    }
    for (k = n + 1; k > idx; k--)
        l[k] = l[k - 1];
    l[idx].pic = i;
    l[idx].parity = par;
    int m = idx + 1;
    for (k = idx + 1; k <= n + 1; k++)
        if (l[k].pic != i || l[k].parity != par)
            l[m++] = l[k];
}

void hf_rl_ctx::reorder_long(hf_ref *l, int idx, int n, int lt_pic_num)
{
    int i;
    int par = 0;
    int k;

    for (i = 0; i < dpb_size; i++) {
        if (dpb[i].used) {
            if (dpb[i].top == 2 && dpb[i].lt_pic_num == lt_pic_num) {
                par = 0;
                break;
            }
            if (dpb[i].bot == 2 && dpb[i].lt_pic_num_bot == lt_pic_num) {
                par = 1;
                break;
            }
        }
    }
    if (i >= dpb_size) {
        i = 0;
        par = 0;
    }
    for (k = n + 1; k > idx; k--)
        l[k] = l[k - 1];
    l[idx].pic = i;
    l[idx].parity = par;
    int m = idx + 1;
    for (k = idx + 1; k <= n + 1; k++)
        if (l[k].pic != i || l[k].parity != par)
            l[m++] = l[k];
}

extern "C" void FUN_082591c0(void) __attribute__((alias("_ZN9hf_rl_ctx13reorder_shortEP6hf_refiii")));
extern "C" void FUN_082592e0(void) __attribute__((alias("_ZN9hf_rl_ctx12reorder_longEP6hf_refiii")));
