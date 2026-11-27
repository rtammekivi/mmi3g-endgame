/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_bits;

unsigned int fy_u1(fy_bits *b) __asm__("FUN_081dada0");
unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");
int fy_se(fy_bits *b) __asm__("FUN_081db0e0");

struct fy_slice {
    int x0;
    int x4;
    int slice_type;
    char pad0[60 - 12];
    int num_ref_idx_l0_minus1;
    int num_ref_idx_l1_minus1;
    char pad1[0x36c - 68];
    int luma_log2_weight_denom;
    int chroma_log2_weight_denom;
    int luma_weight_l0_flag;
    int luma_weight_l1_flag;
    int luma_weight_l0[32];
    int luma_weight_l1[32];
    int luma_offset_l0[32];
    int luma_offset_l1[32];
    int chroma_weight_l0_flag;
    int chroma_weight_l1_flag;
    int chroma_weight_l0[32][2];
    int chroma_weight_l1[32][2];
    int chroma_offset_l0[32][2];
    int chroma_offset_l1[32][2];
};

struct fy_parser;

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_pred_weight_table(fy_parser *p, fy_slice *s) __asm__("FUN_081d0540");

void fy_pred_weight_table(fy_parser *p, fy_slice *s)
{
    int i, j;

    s->luma_log2_weight_denom = fy_ue(fy_bs(p));
    s->chroma_log2_weight_denom = fy_ue(fy_bs(p));
    for (i = 0; i <= s->num_ref_idx_l0_minus1; i++) {
        s->luma_weight_l0_flag = fy_u1(fy_bs(p));
        if (s->luma_weight_l0_flag) {
            s->luma_weight_l0[i] = fy_se(fy_bs(p));
            s->luma_offset_l0[i] = fy_se(fy_bs(p));
        } else {
            s->luma_weight_l0[i] = 1 << s->luma_log2_weight_denom;
            s->luma_offset_l0[i] = 0;
        }
        s->chroma_weight_l0_flag = fy_u1(fy_bs(p));
        if (s->chroma_weight_l0_flag) {
            for (j = 0; j < 2; j++) {
                s->chroma_weight_l0[i][j] = fy_se(fy_bs(p));
                s->chroma_offset_l0[i][j] = fy_se(fy_bs(p));
            }
        } else {
            for (j = 0; j < 2; j++) {
                s->chroma_weight_l0[i][j] = 1 << s->chroma_log2_weight_denom;
                s->chroma_offset_l0[i][j] = 0;
            }
        }
    }
    if (s->slice_type == 1) {
        for (i = 0; i <= s->num_ref_idx_l1_minus1; i++) {
            s->luma_weight_l1_flag = fy_u1(fy_bs(p));
            if (s->luma_weight_l1_flag) {
                s->luma_weight_l1[i] = fy_se(fy_bs(p));
                s->luma_offset_l1[i] = fy_se(fy_bs(p));
            } else {
                s->luma_weight_l1[i] = 1 << s->luma_log2_weight_denom;
                s->luma_offset_l1[i] = 0;
            }
            s->chroma_weight_l1_flag = fy_u1(fy_bs(p));
            if (s->chroma_weight_l1_flag) {
                for (j = 0; j < 2; j++) {
                    s->chroma_weight_l1[i][j] = fy_se(fy_bs(p));
                    s->chroma_offset_l1[i][j] = fy_se(fy_bs(p));
                }
            } else {
                for (j = 0; j < 2; j++) {
                    s->chroma_weight_l1[i][j] = 1 << s->chroma_log2_weight_denom;
                    s->chroma_offset_l1[i][j] = 0;
                }
            }
        }
    }
}
