/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 _Znaj=0x08044fdc _ZdaPv=0x08045984 __movstr_i4_even=0x0804506c */
extern "C" void *memset(void *d, int c, unsigned int n);
void *operator new(unsigned int n);
void *operator new[](unsigned int n);
void operator delete[](void *p);

struct fy_bits;

unsigned int fy_u1(fy_bits *b) __asm__("FUN_081dada0");
unsigned int fy_u2(fy_bits *b) __asm__("FUN_081dade0");
unsigned int fy_un(fy_bits *b, unsigned char n) __asm__("FUN_081dafa0");
unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");
int fy_se(fy_bits *b) __asm__("FUN_081db0e0");

struct fy_pps {
    int pps_id;
    int sps_id;
    int entropy_coding_mode;
    int pic_order_present;
    int num_slice_groups_minus1;
    int slice_group_map_type;
    int run_length_minus1[8];
    int top_left[8];
    int bottom_right[8];
    int slice_group_change_direction;
    int slice_group_change_rate_minus1;
    int pic_size_in_map_units_minus1;
    int *slice_group_id;
    int num_ref_idx_l0_minus1;
    int num_ref_idx_l1_minus1;
    int weighted_pred;
    int weighted_bipred_idc;
    int pic_init_qp_minus26;
    int pic_init_qs_minus26;
    int chroma_qp_index_offset;
    int deblocking_filter_control_present;
    int constrained_intra_pred;
    int redundant_pic_cnt_present;
    int transform_8x8_mode;
    int scaling_matrix_present;
    int scaling_list_present[8];
    unsigned char sl4x4[6][16];
    int use_default4x4[6];
    unsigned char sl8x8[2][64];
    int use_default8x8[2];
    int second_chroma_qp_index_offset;
};

struct fy_sps;

struct fy_ctx {
    char pad0[0x6c94];
    fy_sps *sps[32];
    fy_pps *pps[256];
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_trailing(fy_parser *p) __asm__("FUN_081cfb80");
int fy_more_rbsp(fy_parser *p) __asm__("FUN_081d3360");
void fy_scaling_list(fy_parser *p, unsigned char *list, int n, int *use_default) __asm__("FUN_081cf3e0");
void fy_parse_pps(fy_parser *p) __asm__("FUN_081cf4a0");

void fy_parse_pps(fy_parser *p)
{
    fy_pps tmp;
    int i;
    fy_pps *pps = &tmp;

    memset(pps, 0, sizeof *pps);
    pps->pps_id = fy_ue(fy_bs(p));
    pps->sps_id = fy_ue(fy_bs(p));
    pps->entropy_coding_mode = fy_u1(fy_bs(p));
    pps->pic_order_present = fy_u1(fy_bs(p));
    pps->num_slice_groups_minus1 = fy_ue(fy_bs(p));
    if (pps->num_slice_groups_minus1 > 0) {
        pps->slice_group_map_type = fy_ue(fy_bs(p));
        if (pps->slice_group_map_type == 0) {
            for (int i = 0; i <= pps->num_slice_groups_minus1; i++)
                pps->run_length_minus1[i] = fy_ue(fy_bs(p));
        } else if (pps->slice_group_map_type == 2) {
            for (int i = 0; i < pps->num_slice_groups_minus1; i++) {
                pps->top_left[i] = fy_ue(fy_bs(p));
                pps->bottom_right[i] = fy_ue(fy_bs(p));
            }
        } else if (pps->slice_group_map_type == 3 || pps->slice_group_map_type == 4 || pps->slice_group_map_type == 5) {
            pps->slice_group_change_direction = fy_u1(fy_bs(p));
            pps->slice_group_change_rate_minus1 = fy_ue(fy_bs(p));
        } else if (pps->slice_group_map_type == 6) {
            pps->pic_size_in_map_units_minus1 = fy_ue(fy_bs(p));
            pps->slice_group_id = new int[pps->pic_size_in_map_units_minus1 + 1];
            int bits = 0;
            while (pps->num_slice_groups_minus1 >= (1 << bits))
                bits++;
            for (i = 0; i <= pps->pic_size_in_map_units_minus1; i++)
                pps->slice_group_id[i] = fy_un(fy_bs(p), bits);
        }
    }
    pps->num_ref_idx_l0_minus1 = fy_ue(fy_bs(p));
    pps->num_ref_idx_l1_minus1 = fy_ue(fy_bs(p));
    pps->weighted_pred = fy_u1(fy_bs(p));
    pps->weighted_bipred_idc = fy_u2(fy_bs(p));
    pps->pic_init_qp_minus26 = fy_se(fy_bs(p));
    pps->pic_init_qs_minus26 = fy_se(fy_bs(p));
    pps->second_chroma_qp_index_offset = pps->chroma_qp_index_offset = fy_se(fy_bs(p));
    pps->deblocking_filter_control_present = fy_u1(fy_bs(p));
    pps->constrained_intra_pred = fy_u1(fy_bs(p));
    pps->redundant_pic_cnt_present = fy_u1(fy_bs(p));
    if (fy_more_rbsp(p)) {
        pps->transform_8x8_mode = fy_u1(fy_bs(p));
        pps->scaling_matrix_present = fy_u1(fy_bs(p));
        if (pps->scaling_matrix_present) {
            for (i = 0; i < 6 + 2 * pps->transform_8x8_mode; i++) {
                pps->scaling_list_present[i] = fy_u1(fy_bs(p));
                if (pps->scaling_list_present[i]) {
                    if (i < 6)
                        fy_scaling_list(p, pps->sl4x4[i], 16, &pps->use_default4x4[i]);
                    else
                        fy_scaling_list(p, pps->sl8x8[i - 6], 64, &pps->use_default8x8[i - 6]);
                }
            }
        }
        pps->second_chroma_qp_index_offset = fy_se(fy_bs(p));
    }
    fy_trailing(p);
    fy_ctx *c = &p->ctx;
    if (!c->pps[pps->pps_id])
        c->pps[pps->pps_id] = new fy_pps;
    else if (c->pps[pps->pps_id]->slice_group_id)
        delete[] c->pps[pps->pps_id]->slice_group_id;
    *c->pps[pps->pps_id] = *pps;
}
