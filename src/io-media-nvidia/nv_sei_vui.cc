/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znwj=0x08045c60 */
struct hf_bits;
unsigned int hf_bs_un(hf_bits *b, unsigned char n) __asm__("FUN_081dafa0");
unsigned int hf_bs_ue(hf_bits *b) __asm__("FUN_081db060");

struct CSeiVuiI {
    virtual void key();
    virtual ~CSeiVuiI() {}
};

struct CImplSeiVui : CSeiVuiI {
    virtual void key2();
    virtual ~CImplSeiVui();
    int f4;
    hf_bits *bs;
    char p00c[0xbcc - 0xc];
    unsigned int ar_idc;
    unsigned int ar_present;
    unsigned int bit_rate_scale;
    unsigned int bit_rate_value[32];
    unsigned int bs_restriction;
    unsigned int cbr_flag[32];
    unsigned int chroma_loc_present;
    unsigned int chroma_bottom;
    unsigned int chroma_top;
    unsigned int colour_desc;
    unsigned int colour_primaries;
    int cpb_cnt;
    unsigned int cpb_removal_len;
    unsigned int cpb_size_scale;
    unsigned int cpb_size_value[32];
    unsigned int dpb_output_len;
    unsigned int fixed_frame_rate;
    unsigned int init_delay_len;
    unsigned int log2_mv_h;
    unsigned int log2_mv_v;
    unsigned int low_delay;
    unsigned int matrix;
    unsigned int max_bits_mb;
    unsigned int max_bytes_pic;
    unsigned int max_dec_buf;
    unsigned int mv_over_pic;
    unsigned int nal_hrd;
    unsigned int num_reorder;
    unsigned int num_units;
    unsigned int overscan_appropriate;
    unsigned int overscan_present;
    unsigned int pic_struct_present;
    unsigned int sar_height;
    unsigned int sar_width;
    unsigned int time_offset_len;
    unsigned int time_scale;
    unsigned int timing_present;
    unsigned int transfer;
    unsigned int vcl_hrd;
    unsigned int video_format;
    unsigned int full_range;
    unsigned int signal_type_present;
    int arg;

    void vui();
    void hrd();
};

extern "C" CSeiVuiI *hf_sei_vui_create() __asm__("FUN_08258440");

void CImplSeiVui::vui()
{
    ar_present = hf_bs_un(bs, 1);
    if (ar_present) {
        ar_idc = hf_bs_un(bs, 8);
        if (ar_idc == 0xff) {
            sar_width = hf_bs_un(bs, 16);
            sar_height = hf_bs_un(bs, 16);
        }
    }
    overscan_present = hf_bs_un(bs, 1);
    if (overscan_present)
        overscan_appropriate = hf_bs_un(bs, 1);
    signal_type_present = hf_bs_un(bs, 1);
    if (signal_type_present) {
        video_format = hf_bs_un(bs, 3);
        full_range = hf_bs_un(bs, 1);
        colour_desc = hf_bs_un(bs, 1);
        if (colour_desc) {
            colour_primaries = hf_bs_un(bs, 8);
            transfer = hf_bs_un(bs, 8);
            matrix = hf_bs_un(bs, 8);
        }
    }
    chroma_loc_present = hf_bs_un(bs, 1);
    if (chroma_loc_present) {
        chroma_top = hf_bs_ue(bs);
        chroma_bottom = hf_bs_ue(bs);
    }
    timing_present = hf_bs_un(bs, 1);
    if (timing_present) {
        num_units = hf_bs_un(bs, 32);
        time_scale = hf_bs_un(bs, 32);
        fixed_frame_rate = hf_bs_un(bs, 1);
    }
    nal_hrd = hf_bs_un(bs, 1);
    if (nal_hrd)
        hrd();
    vcl_hrd = hf_bs_un(bs, 1);
    if (vcl_hrd)
        hrd();
    if (nal_hrd || vcl_hrd)
        low_delay = hf_bs_un(bs, 1);
    pic_struct_present = hf_bs_un(bs, 1);
    bs_restriction = hf_bs_un(bs, 1);
    if (bs_restriction) {
        mv_over_pic = hf_bs_un(bs, 1);
        max_bytes_pic = hf_bs_ue(bs);
        max_bits_mb = hf_bs_ue(bs);
        log2_mv_h = hf_bs_ue(bs);
        log2_mv_v = hf_bs_ue(bs);
        num_reorder = hf_bs_ue(bs);
        max_dec_buf = hf_bs_ue(bs);
    }
}

void CImplSeiVui::hrd()
{
    cpb_cnt = hf_bs_ue(bs);
    bit_rate_scale = hf_bs_un(bs, 4);
    cpb_size_scale = hf_bs_un(bs, 4);
    for (int i = 0; i <= cpb_cnt; i++) {
        bit_rate_value[i] = hf_bs_ue(bs);
        cpb_size_value[i] = hf_bs_ue(bs);
        cbr_flag[i] = hf_bs_un(bs, 1);
    }
    init_delay_len = hf_bs_un(bs, 5);
    cpb_removal_len = hf_bs_un(bs, 5);
    dpb_output_len = hf_bs_un(bs, 5);
    time_offset_len = hf_bs_un(bs, 5);
}

CSeiVuiI *hf_sei_vui_create()
{
    return new CImplSeiVui;
}

__asm__(".set _ZTV11CImplSeiVui, d_082bfa50\n\t.set _ZTV8CSeiVuiI, d_082bface + 2");
extern "C" void FUN_082580a0(void) __attribute__((alias("_ZN11CImplSeiVui3vuiEv")));
extern "C" void FUN_08258360(void) __attribute__((alias("_ZN11CImplSeiVui3hrdEv")));
