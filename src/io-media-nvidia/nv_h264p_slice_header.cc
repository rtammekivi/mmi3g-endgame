/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 _Znaj=0x08044fdc _ZdaPv=0x08045984 __sdivsi3_i4=0x08045000 __movstr_i4_odd=0x0804527c */
extern "C" void *memset(void *d, int c, unsigned int n);
void *operator new[](unsigned int n);
void operator delete[](void *p);

struct fy_bits;

unsigned int fy_u1(fy_bits *b) __asm__("FUN_081dada0");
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
};

struct fy_sps {
    char pad0[0x158];
    int log2_max_frame_num;
    int poc_type;
    int log2_max_poc_lsb;
    int delta_pic_order_always_zero;
    int offset_for_non_ref_pic;
    int offset_for_top_to_bottom;
    int num_ref_frames_in_poc_cycle;
    int offset_for_ref_frame[255];
    int num_ref_frames;
    int gaps_allowed;
    int width_mbs;
    int height_map_units;
    int frame_mbs_only;
    int mb_adaptive;
};

struct fy_nal {
    int ref_idc;
    int unit_type;
};

struct fy_slice {
    int first_mb;
    int raw_type;
    int slice_type;
    int pps_id;
    int frame_num;
    int field_pic;
    int bottom_field;
    int idr_pic_id;
    int poc_lsb;
    int delta_poc_bottom;
    int delta_poc0;
    int delta_poc1;
    int redundant_pic_cnt;
    int direct_spatial_mv_pred;
    int num_ref_idx_override;
    int num_ref_idx_l0_minus1;
    int num_ref_idx_l1_minus1;
    int cabac_init_idc;
    int slice_qp_delta;
    int sp_for_switch;
    int slice_qs_delta;
    int disable_deblocking;
    int alpha_c0_offset_div2;
    int beta_offset_div2;
    int slice_group_change_cycle;
    char pad0[0xc14 - 100];
    fy_nal nal;
};

struct fy_store {
    virtual void f0();
    virtual void f1();
    virtual int get(int idx, int field, int size, void **buf);
};

struct fy_out {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual int limit();
};

struct fy_mbs {
    char x[112];
};

struct fy_frame {
    fy_store *store;
    void *buf0;
    int x8;
    void *buf1;
    int x16;
    void *buf2;
    int x24;
    int width;
    int height;
};

struct fy_fmo {
    char pad[0x6c64 - 0x6c28];
};

struct fy_ctx {
    int pic_size_in_map_units;
    char pad4[60];
    fy_frame frame;
    char pad64[0x4ee8 - 100];
    unsigned int fields;
    int stopped;
    char pad4ef0[8];
    fy_mbs *mbs;
    int x4efc;
    int slice_id;
    char pad4f04[0x6c28 - 0x4f04];
    fy_fmo fmo;
    int width;
    int x6c68;
    int height_map_units;
    int mbaff;
    int height;
    int size;
    char pad6c7c[0x6c90 - 0x6c7c];
    fy_nal *nal;
    fy_sps *sps_tab[32];
    fy_pps *pps_tab[256];
    fy_sps *sps;
    fy_pps *pps;
    fy_slice slice_buf;
    fy_slice *slice;
    fy_out *out;
    char pad7d40[0x7d90 - 0x7d40];
    unsigned int max_frames;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;

    void fz_alloc(int n, int field) __asm__("FUN_081d7500");
};

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_ref_pic_list_reordering(fy_parser *p, fy_slice *s) __asm__("FUN_081d03c0");
void fy_pred_weight_table(fy_parser *p, fy_slice *s) __asm__("FUN_081d0540");
void fy_dec_ref_pic_marking(fy_parser *p, fy_slice *s) __asm__("FUN_081d0800");
int fy_new_picture(fy_parser *p, const fy_slice *a, const fy_slice *b) __asm__("FUN_081d3e80");
int fy_flush_pending(fy_parser *p) __asm__("FUN_081d4660");
int fy_ev_sps(fy_parser *p, const fy_sps *sps) __asm__("FUN_081d3f80");
int fy_ev_picture(fy_parser *p, const fy_pps *pps, const fy_slice *slice) __asm__("FUN_081d3fe0");
void fy_fmo_init(fy_fmo *f, fy_sps *sps, fy_pps *pps, fy_slice *slice) __asm__("FUN_081d50a0");

void fy_slice_header(fy_parser *p) __asm__("FUN_081cfbe0");

void fy_slice_header(fy_parser *p)
{
    fy_slice tmp;
    fy_ctx *c = &p->ctx;
    fy_slice *prev = c->slice;

    c->slice = &tmp;
    memset(&tmp, 0, sizeof tmp);
    c->slice->nal = *c->nal;
    c->slice->first_mb = fy_ue(fy_bs(p));
    c->slice->raw_type = fy_ue(fy_bs(p));
    c->slice->slice_type = c->slice->raw_type % 5;
    c->slice->pps_id = fy_ue(fy_bs(p));
    c->pps = c->pps_tab[c->slice->pps_id];
    c->sps = c->sps_tab[c->pps->sps_id];
    c->slice->frame_num = fy_un(fy_bs(p), c->sps->log2_max_frame_num + 4);
    if (!c->sps->frame_mbs_only) {
        c->slice->field_pic = fy_u1(fy_bs(p));
        if (c->slice->field_pic)
            c->slice->bottom_field = fy_u1(fy_bs(p));
    }
    if (c->slice->nal.unit_type == 5)
        c->slice->idr_pic_id = fy_ue(fy_bs(p));
    if (c->sps->poc_type == 0) {
        c->slice->poc_lsb = fy_un(fy_bs(p), c->sps->log2_max_poc_lsb + 4);
        if (c->pps->pic_order_present && !c->slice->field_pic)
            c->slice->delta_poc_bottom = fy_se(fy_bs(p));
    }
    if (c->sps->poc_type == 1 && !c->sps->delta_pic_order_always_zero) {
        c->slice->delta_poc0 = fy_se(fy_bs(p));
        if (c->pps->pic_order_present && !c->slice->field_pic)
            c->slice->delta_poc1 = fy_se(fy_bs(p));
    }
    if (c->pps->redundant_pic_cnt_present)
        c->slice->redundant_pic_cnt = fy_ue(fy_bs(p));
    if (c->slice->slice_type == 1)
        c->slice->direct_spatial_mv_pred = fy_u1(fy_bs(p));
    if (c->slice->slice_type == 0 || c->slice->slice_type == 3 || c->slice->slice_type == 1) {
        c->slice->num_ref_idx_override = fy_u1(fy_bs(p));
        if (c->slice->num_ref_idx_override) {
            c->slice->num_ref_idx_l0_minus1 = fy_ue(fy_bs(p));
            if (c->slice->slice_type == 1)
                c->slice->num_ref_idx_l1_minus1 = fy_ue(fy_bs(p));
        } else {
            c->slice->num_ref_idx_l0_minus1 = c->pps->num_ref_idx_l0_minus1;
            c->slice->num_ref_idx_l1_minus1 = c->pps->num_ref_idx_l1_minus1;
        }
    }
    fy_ref_pic_list_reordering(p, c->slice);
    if ((c->pps->weighted_pred && (c->slice->slice_type == 0 || c->slice->slice_type == 3))
        || (c->pps->weighted_bipred_idc == 1 && c->slice->slice_type == 1))
        fy_pred_weight_table(p, c->slice);
    if (c->slice->nal.ref_idc)
        fy_dec_ref_pic_marking(p, c->slice);
    if (c->pps->entropy_coding_mode && c->slice->slice_type != 2 && c->slice->slice_type != 4)
        c->slice->cabac_init_idc = fy_ue(fy_bs(p));
    c->slice->slice_qp_delta = fy_se(fy_bs(p));
    if (c->slice->slice_type == 3 || c->slice->slice_type == 4) {
        if (c->slice->slice_type == 3)
            c->slice->sp_for_switch = fy_u1(fy_bs(p));
        c->slice->slice_qs_delta = fy_se(fy_bs(p));
    }
    if (c->pps->deblocking_filter_control_present) {
        c->slice->disable_deblocking = fy_ue(fy_bs(p));
        if (c->slice->disable_deblocking != 1) {
            c->slice->alpha_c0_offset_div2 = fy_se(fy_bs(p));
            c->slice->beta_offset_div2 = fy_se(fy_bs(p));
        }
    }
    if (c->pps->num_slice_groups_minus1 > 0 && c->pps->slice_group_map_type >= 3 && c->pps->slice_group_map_type <= 5) {
        int units = (c->sps->width_mbs + 1) * (c->sps->height_map_units + 1);
        int rate = c->pps->slice_group_change_rate_minus1 + 1;
        int n = (units + rate - 1) / rate;
        int bits = 0;
        while (n >= (1 << bits))
            bits++;
        c->slice->slice_group_change_cycle = fy_un(fy_bs(p), bits);
    }
    if (fy_new_picture(p, prev, c->slice)) {
        if (prev)
            fy_flush_pending(p);
        if (c->max_frames) {
            c->fields += c->slice->field_pic ? 1 : 2;
            if (c->fields > c->max_frames * 2) {
                c->stopped = 1;
                c->out->limit();
                c->slice = 0;
                return;
            }
        }
        if (c->slice->nal.unit_type == 5)
            fy_ev_sps(p, c->sps);
        c->width = c->sps->width_mbs + 1;
        c->height_map_units = c->sps->height_map_units + 1;
        c->pic_size_in_map_units = c->width * c->height_map_units;
        int height = (2 - c->sps->frame_mbs_only) * c->height_map_units;
        c->mbaff = c->sps->mb_adaptive && !c->slice->field_pic;
        c->height = height / (1 + c->slice->field_pic);
        c->size = c->width * c->height;
        if (c->slice->nal.unit_type == 5)
            p->fz_alloc(c->width, c->sps->mb_adaptive);
        int size = c->width * height;
        int field = c->slice->field_pic ? (c->slice->bottom_field ? 2 : 1) : 0;
        c->frame.store->get(0, field, size, &p->ctx.frame.buf0);
        c->frame.store->get(1, field, size, &p->ctx.frame.buf1);
        c->frame.store->get(2, field, size, &p->ctx.frame.buf2);
        fy_ev_picture(p, c->pps, c->slice);
        c->slice_id = 0;
        if (c->width != c->frame.width || height != c->frame.height) {
            int n = c->width * height;
            if (c->mbs)
                delete[] c->mbs;
            c->mbs = 0;
            if (n)
                c->mbs = new fy_mbs[n];
            c->frame.width = c->width;
            c->frame.height = height;
        }
        fy_fmo_init(&p->ctx.fmo, c->sps, c->pps, c->slice);
    }
    c->slice = &p->ctx.slice_buf;
    *c->slice = tmp;
}
