/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion */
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

extern "C" void hf_sei_scene(hf_sei *t, int size) __asm__("FUN_082578e0");
extern "C" void hf_sei_ss_info(hf_sei *t, int size) __asm__("FUN_08257960");
extern "C" void hf_sei_ss_layer(hf_sei *t, int size) __asm__("FUN_08257a00");
extern "C" void hf_sei_ss_char(hf_sei *t, int size) __asm__("FUN_08257a80");
extern "C" void hf_sei_freeze(hf_sei *t, int size) __asm__("FUN_08257b80");
extern "C" void hf_sei_release(hf_sei *t, int size) __asm__("FUN_08257ba0");
extern "C" void hf_sei_snapshot(hf_sei *t, int size) __asm__("FUN_08257bc0");
extern "C" void hf_sei_pr_start(hf_sei *t, int size) __asm__("FUN_08257be0");
extern "C" void hf_sei_pr_end(hf_sei *t, int size) __asm__("FUN_08257c20");
extern "C" void hf_sei_mcts(hf_sei *t, int size) __asm__("FUN_08257c40");

void hf_sei_scene(hf_sei *t, int size)
{
    t->scene_present = hf_bs_un(t->bs, 1);
    if (t->scene_present) {
        t->scene_id = hf_bs_ue(t->bs);
        t->transition = hf_bs_ue(t->bs);
        if (t->transition > 3)
            t->second_id = hf_bs_ue(t->bs);
    }
}

void hf_sei_ss_info(hf_sei *t, int size)
{
    t->layer_num = hf_bs_ue(t->bs);
    t->sub_seq_id = hf_bs_ue(t->bs);
    t->first_ref_pic = hf_bs_un(t->bs, 1);
    t->leading = hf_bs_un(t->bs, 1);
    t->last_pic = hf_bs_un(t->bs, 1);
    t->ssfn_present = hf_bs_un(t->bs, 1);
    if (t->ssfn_present)
        t->ssf_num = hf_bs_ue(t->bs);
}

void hf_sei_ss_layer(hf_sei *t, int size)
{
    t->num_layers = hf_bs_ue(t->bs);
    for (int i = 0; i <= t->num_layers; i++) {
        t->accurate = hf_bs_un(t->bs, 1);
        t->avg_bit_rate = hf_bs_un(t->bs, 16);
        t->avg_frame_rate = hf_bs_un(t->bs, 16);
    }
}

void hf_sei_ss_char(hf_sei *t, int size)
{
    t->layer_num = hf_bs_ue(t->bs);
    t->sub_seq_id = hf_bs_ue(t->bs);
    t->duration_flag = hf_bs_un(t->bs, 1);
    if (t->duration_flag)
        t->duration = hf_bs_un(t->bs, 32);
    t->avg_rate_flag = hf_bs_un(t->bs, 1);
    if (t->avg_rate_flag) {
        t->accurate = hf_bs_un(t->bs, 1);
        t->avg_bit_rate = hf_bs_un(t->bs, 16);
        t->avg_frame_rate = hf_bs_un(t->bs, 16);
    }
    t->num_ref = hf_bs_ue(t->bs);
    for (int i = 0; i < t->num_ref; i++) {
        t->ref_layer = hf_bs_ue(t->bs);
        t->ref_id = hf_bs_ue(t->bs);
        t->ref_dir = hf_bs_un(t->bs, 1);
    }
}

void hf_sei_freeze(hf_sei *t, int size)
{
    t->ffreeze_period = hf_bs_ue(t->bs);
}

void hf_sei_release(hf_sei *t, int size)
{
}

void hf_sei_snapshot(hf_sei *t, int size)
{
    t->snapshot_id = hf_bs_ue(t->bs);
}

void hf_sei_pr_start(hf_sei *t, int size)
{
    t->pr_id = hf_bs_ue(t->bs);
    t->pr_num_frames = hf_bs_ue(t->bs);
}

void hf_sei_pr_end(hf_sei *t, int size)
{
    t->pr_id = hf_bs_ue(t->bs);
}

void hf_sei_mcts(hf_sei *t, int size)
{
    t->num_sg = hf_bs_ue(t->bs);
    int bits = 0;
    for (unsigned int n = t->num_sg; n; n >>= 1)
        bits++;
    for (int i = 0; i <= t->num_sg; i++)
        hf_bs_un(t->bs, bits);
    t->mcs_exact = hf_bs_un(t->bs, 1);
    t->ps_rect_flag = hf_bs_un(t->bs, 1);
    if (t->ps_rect_flag)
        t->ps_id = hf_bs_ue(t->bs);
}
