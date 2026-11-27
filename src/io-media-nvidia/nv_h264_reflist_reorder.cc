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

__asm__(".set _ZN9hf_rl_ctx12reorder_listEP6hf_refiP13hf_reorder_op, FUN_082590a0");
extern "C" void FUN_08259000(void) __attribute__((alias("_ZN9hf_rl_ctx7reorderEP6hf_refS1_")));
