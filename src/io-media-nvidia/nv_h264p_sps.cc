/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse-lm */
/* asmtree-syms: memset=0x08045954 _Znwj=0x08045c60 __movstr_i4_odd=0x0804527c */
extern "C" void *memset(void *d, int c, unsigned int n);
void *operator new(unsigned int n);

struct fy_bits;

unsigned int fy_u1(fy_bits *b) __asm__("FUN_081dada0");
unsigned int fy_u4(fy_bits *b) __asm__("FUN_081dae60");
unsigned int fy_u8(fy_bits *b) __asm__("FUN_081daf60");
unsigned int fy_ue(fy_bits *b) __asm__("FUN_081db060");
int fy_se(fy_bits *b) __asm__("FUN_081db0e0");

struct fy_sps {
    int profile_idc;
    int constraint0;
    int constraint1;
    int constraint2;
    int constraint3;
    int reserved;
    int level_idc;
    int sps_id;
    int chroma_format_idc;
    int separate_colour_plane;
    int bit_depth_luma;
    int bit_depth_chroma;
    int qpprime_bypass;
    int scaling_matrix_present;
    int scaling_list_present[8];
    unsigned char sl4x4[6][16];
    int use_default4x4[6];
    unsigned char sl8x8[2][64];
    int use_default8x8[2];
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
    int direct_8x8;
    int cropping;
    int crop_left;
    int crop_right;
    int crop_top;
    int crop_bottom;
    int vui_present;
};

struct fy_vui {
    virtual void f0();
    virtual void f1();
    virtual void parse();
};

struct fy_ctx {
    char pad0[0x6c94];
    fy_sps *sps[32];
    char pad1[0x7dc4 - 0x6c94 - 128];
    fy_vui *vui;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

static inline fy_bits *fy_bs(fy_parser *p)
{
    return (fy_bits *)((char *)p + 0x7e0c);
}

void fy_next_nal(fy_parser *p) __asm__("FUN_081cfb80");
void fy_scaling_list(fy_parser *p, unsigned char *list, int n, int *use_default) __asm__("FUN_081cf3e0");
void fy_parse_sps(fy_parser *p) __asm__("FUN_081cf020");

void fy_parse_sps(fy_parser *p)
{
    fy_sps sps;

    memset(&sps, 0, sizeof sps);
    sps.chroma_format_idc = 1;
    sps.profile_idc = fy_u8(fy_bs(p));
    sps.constraint0 = fy_u1(fy_bs(p));
    sps.constraint1 = fy_u1(fy_bs(p));
    sps.constraint2 = fy_u1(fy_bs(p));
    sps.constraint3 = fy_u1(fy_bs(p));
    sps.reserved = fy_u4(fy_bs(p));
    sps.level_idc = fy_u8(fy_bs(p));
    sps.sps_id = fy_ue(fy_bs(p));
    if (sps.profile_idc == 100 || sps.profile_idc == 110 || sps.profile_idc == 122 || sps.profile_idc == 144) {
        sps.chroma_format_idc = fy_ue(fy_bs(p));
        if (sps.chroma_format_idc == 3)
            sps.separate_colour_plane = fy_u1(fy_bs(p));
        sps.bit_depth_luma = fy_ue(fy_bs(p));
        sps.bit_depth_chroma = fy_ue(fy_bs(p));
        sps.qpprime_bypass = fy_u1(fy_bs(p));
        sps.scaling_matrix_present = fy_u1(fy_bs(p));
        if (sps.scaling_matrix_present) {
            int i = 0;
            int five = 5;
            int seven = 7;
            unsigned int (*u1)(fy_bits *) = fy_u1;
            void (*sl4)(fy_parser *, unsigned char *, int, int *) = fy_scaling_list;
            void (*sl8)(fy_parser *, unsigned char *, int, int *) = fy_scaling_list;
            int *d8 = sps.use_default8x8 - 6;
            unsigned char *l8 = sps.sl8x8[0] - 6 * 64;
            int *d4 = sps.use_default4x4;
            int *pr = (int *)&sps;
            unsigned char *l4 = sps.sl4x4[0];
            for (; i <= seven; i++, pr++, l4 += 16, d4++, l8 += 64, d8++) {
            pr[14] = u1(fy_bs(p));
            if (pr[14]) {
                if (__builtin_expect(i <= five, 1))
                    sl4(p, l4, 16, d4);
                else
                    sl8(p, l8, 64, d8);
            }
            }
        }
    }
    sps.log2_max_frame_num = fy_ue(fy_bs(p));
    sps.poc_type = fy_ue(fy_bs(p));
    if (sps.poc_type == 0) {
        sps.log2_max_poc_lsb = fy_ue(fy_bs(p));
    } else if (sps.poc_type == 1) {
        sps.delta_pic_order_always_zero = fy_u1(fy_bs(p));
        sps.offset_for_non_ref_pic = fy_se(fy_bs(p));
        sps.offset_for_top_to_bottom = fy_se(fy_bs(p));
        sps.num_ref_frames_in_poc_cycle = fy_ue(fy_bs(p));
        for (int i = 0; i < sps.num_ref_frames_in_poc_cycle; i++)
            sps.offset_for_ref_frame[i] = fy_se(fy_bs(p));
    }
    sps.num_ref_frames = fy_ue(fy_bs(p));
    sps.gaps_allowed = fy_u1(fy_bs(p));
    sps.width_mbs = fy_ue(fy_bs(p));
    sps.height_map_units = fy_ue(fy_bs(p));
    sps.frame_mbs_only = fy_u1(fy_bs(p));
    if (!sps.frame_mbs_only)
        sps.mb_adaptive = fy_u1(fy_bs(p));
    sps.direct_8x8 = fy_u1(fy_bs(p));
    sps.cropping = fy_u1(fy_bs(p));
    if (sps.cropping) {
        sps.crop_left = fy_ue(fy_bs(p));
        sps.crop_right = fy_ue(fy_bs(p));
        sps.crop_top = fy_ue(fy_bs(p));
        sps.crop_bottom = fy_ue(fy_bs(p));
    }
    sps.vui_present = fy_u1(fy_bs(p));
    fy_ctx *c = &p->ctx;
    if (sps.vui_present)
        c->vui->parse();
    fy_next_nal(p);
    if (!c->sps[sps.sps_id])
        c->sps[sps.sps_id] = new fy_sps;
    *c->sps[sps.sps_id] = sps;
}
