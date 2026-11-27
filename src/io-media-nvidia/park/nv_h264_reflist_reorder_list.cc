/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_ref {
    int pic;
    int parity;
};

struct hf_reorder_op {
    int idc;
    int abs_diff;
    int lt_pic_num;
};

struct hf_rl_ctx {
    int p0[2];
    int log2_max_frame_num;
    char p0c[0x424 - 0xc];
    int num_ref_l0;
    int num_ref_l1;
    char p42c[0x43c - 0x42c];
    int frame_num;
    int field_pic;
    char p444[0x464 - 0x444];
    int override;
    int num_ref_l0_ovr;
    int num_ref_l1_ovr;
    char p470[0x490 - 0x470];
    int reorder_l0;
    int reorder_l1;
    hf_reorder_op ops_l0[32];
    hf_reorder_op ops_l1[32];

    int reorder(hf_ref *l0, hf_ref *l1);
    void reorder_list(hf_ref *l, int n, hf_reorder_op *ops);
    void reorder_short(hf_ref *l, int idx, int n, int pic_num);
    int reorder_long(hf_ref *l, int idx, int n, int lt_pic_num);
};

int hf_rl_ctx::reorder(hf_ref *l0, hf_ref *l1)
{
    if (reorder_l0)
        reorder_list(l0, override ? num_ref_l0_ovr : num_ref_l0, ops_l0);
    if (reorder_l1)
        reorder_list(l1, override ? num_ref_l1_ovr : num_ref_l1, ops_l1);
    return 0;
}

void hf_rl_ctx::reorder_list(hf_ref *l, int n, hf_reorder_op *ops)
{
    int max_frame_num = 1 << (log2_max_frame_num + 4);
    int max_pic_num;
    int cur_pic_num;

    if (!field_pic) {
        cur_pic_num = frame_num;
        max_pic_num = max_frame_num;
    } else {
        cur_pic_num = 2 * frame_num + 1;
        max_pic_num = 2 * max_frame_num;
    }
    int pred = cur_pic_num;
    int i = 0;
    do {
        int idc = ops[i].idc;
        if (idc >= 0) {
            if (idc > 1) {
                if (idc == 2)
                    reorder_long(l, i, n, ops[i].lt_pic_num);
            } else {
                int no_wrap;
                if (idc == 0) {
                    pred -= ops[i].abs_diff;
                    if (pred - 1 < 0)
                        no_wrap = pred + max_pic_num - 1;
                    else
                        no_wrap = pred - 1;
                } else {
                    if (pred + ops[i].abs_diff + 1 >= max_pic_num)
                        no_wrap = pred + ops[i].abs_diff - max_pic_num + 1;
                    else
                        no_wrap = pred + ops[i].abs_diff + 1;
                }
                pred = no_wrap;
                int pic_num;
                if (no_wrap > cur_pic_num)
                    pic_num = no_wrap - max_pic_num;
                else
                    pic_num = no_wrap;
                reorder_short(l, i, n, pic_num);
            }
        }
    } while (ops[i++].idc != 3);
}

__asm__(".set _ZN9hf_rl_ctx13reorder_shortEP6hf_refiii, FUN_082591c0\n\t"
        ".set _ZN9hf_rl_ctx12reorder_longEP6hf_refiii, FUN_082592e0");
extern "C" void FUN_08259000(void) __attribute__((alias("_ZN9hf_rl_ctx7reorderEP6hf_refS1_")));
extern "C" void FUN_082590a0(void) __attribute__((alias("_ZN9hf_rl_ctx12reorder_listEP6hf_refiP13hf_reorder_op")));
