/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_bits;
unsigned int hf_bs_read8(hf_bits *b) __asm__("FUN_081daf60");
unsigned int hf_bs_un(hf_bits *b, unsigned char n) __asm__("FUN_081dafa0");
int hf_bs_put(hf_bits *b, unsigned char n, unsigned int v) __asm__("FUN_081db000");
unsigned int hf_bs_ue(hf_bits *b) __asm__("FUN_081db060");
int hf_bs_se(hf_bits *b) __asm__("FUN_081db0e0");

struct hf_sei {
    int vptr;
    int f4;
    hf_bits *bs;
    char p00c[0x8c - 0xc];
    unsigned int accurate;
    unsigned int avg_bit_rate;
    unsigned int avg_frame_rate;
    unsigned int avg_rate_flag;
    char p09c[0xa0 - 0x9c];
    unsigned int broken_link;
    unsigned int changing_sg;
    char p0a8[0x6dc - 0xa8];
    unsigned int cur_left_view;
    unsigned int dfd_cancel;
    unsigned int dfd_period;
    unsigned int dfd_constraint;
    char p6ec[0x730 - 0x6ec];
    unsigned int dfd_prior;
    char p734[0x738 - 0x734];
    unsigned int duration_flag;
    unsigned int exact_match;
    unsigned int mcs_exact;
    unsigned int field_views;
    char p748[0x768 - 0x748];
    unsigned int first_ref_pic;
    int frame_mbs_only;
    unsigned int ffreeze_period;
    char p774[0xa00 - 0x774];
    unsigned int country;
    unsigned int country_ext;
    unsigned int ud_byte;
    unsigned int last_pic;
    unsigned int leading;
    unsigned int left_contained;
    char pa18[0xa34 - 0xa18];
    unsigned int next_second_view;
    char pa38[0xa5c - 0xa38];
    int num_ref;
    unsigned int pr_num_frames;
    int num_sg;
    char pa68[0xa6c - 0xa68];
    int num_layers;
    char pa70[0xa74 - 0xa70];
    unsigned int bottom_field;
    unsigned int field_flag;
    unsigned int orig_frame_num;
    unsigned int orig_idr;
    int ps_cnt;
    int ps_bottom[3];
    unsigned int ps_cancel;
    unsigned int ps_rect_flag;
    unsigned int ps_id;
    int ps_left[3];
    unsigned int ps_period;
    int ps_right[3];
    int ps_top[3];
    char pac8[0xad0 - 0xac8];
    unsigned int pr_id;
    unsigned int recovery_cnt;
    unsigned int ref_dir;
    unsigned int ref_id;
    unsigned int ref_layer;
    unsigned int reserved_byte;
    unsigned int right_contained;
    unsigned int scene_id;
    unsigned int scene_present;
    int transition;
    unsigned int second_id;
    char pafc[0xb10 - 0xafc];
    unsigned int snapshot_id;
    char pb14[0xb98 - 0xb14];
    unsigned int duration;
    unsigned int ssf_num;
    unsigned int ssfn_present;
    unsigned int sub_seq_id;
    unsigned int layer_num;
    char pbac[0xbbc - 0xbac];
    unsigned int top_left_view;
    unsigned int ud_unreg;
    unsigned int uuid;
};

extern "C" void hf_sei_deblock(hf_sei *t, int size) __asm__("FUN_08257f40");
extern "C" void hf_sei_stereo(hf_sei *t, int size) __asm__("FUN_08257fc0");
extern "C" void hf_sei_reserved(hf_sei *t, int size) __asm__("FUN_08258060");

void hf_sei_deblock(hf_sei *t, int size)
{
    t->dfd_cancel = hf_bs_un(t->bs, 1);
    if (!t->dfd_cancel) {
        t->dfd_prior = hf_bs_un(t->bs, 1);
        t->dfd_constraint = hf_bs_un(t->bs, 1);
        t->dfd_period = hf_bs_ue(t->bs);
    }
}

void hf_sei_stereo(hf_sei *t, int size)
{
    t->field_views = hf_bs_un(t->bs, 1);
    if (t->field_views) {
        t->top_left_view = hf_bs_un(t->bs, 1);
    } else {
        t->cur_left_view = hf_bs_un(t->bs, 1);
        t->next_second_view = hf_bs_un(t->bs, 1);
    }
    t->left_contained = hf_bs_un(t->bs, 1);
    t->right_contained = hf_bs_un(t->bs, 1);
}

void hf_sei_reserved(hf_sei *t, int size)
{
    for (int i = 0; i < size; i++)
        t->reserved_byte = hf_bs_read8(t->bs);
}
