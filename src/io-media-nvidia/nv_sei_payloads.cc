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
    char p0a8[0x738 - 0xa8];
    unsigned int duration_flag;
    unsigned int exact_match;
    char p740[0x768 - 0x740];
    unsigned int first_ref_pic;
    int frame_mbs_only;
    unsigned int ffreeze_period;
    char p774[0xa00 - 0x774];
    unsigned int country;
    unsigned int country_ext;
    unsigned int ud_byte;
    unsigned int last_pic;
    unsigned int leading;
    char pa14[0xa5c - 0xa14];
    int num_ref;
    unsigned int pr_num_frames;
    char pa64[0xa6c - 0xa64];
    int num_layers;
    char pa70[0xa74 - 0xa70];
    unsigned int bottom_field;
    unsigned int field_flag;
    unsigned int orig_frame_num;
    unsigned int orig_idr;
    int ps_cnt;
    int ps_bottom[3];
    unsigned int ps_cancel;
    int pa98;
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
    char pae4[0xaec - 0xae4];
    unsigned int scene_id;
    unsigned int scene_present;
    unsigned int transition;
    unsigned int second_id;
    char pafc[0xb10 - 0xafc];
    unsigned int snapshot_id;
    char pb14[0xb98 - 0xb14];
    unsigned int duration;
    unsigned int ssf_num;
    unsigned int ssfn_present;
    unsigned int sub_seq_id;
    unsigned int layer_num;
    char pbac[0xbc0 - 0xbac];
    unsigned int ud_unreg;
    unsigned int uuid;
};

extern "C" void hf_sei_pan_scan(hf_sei *t, int size) __asm__("FUN_082573c0");
extern "C" void hf_sei_filler(hf_sei *t, int size) __asm__("FUN_08257460");
extern "C" void hf_sei_ud_reg(hf_sei *t, int size) __asm__("FUN_082574a0");
extern "C" void hf_sei_ud_unreg(hf_sei *t, int size) __asm__("FUN_08257520");
extern "C" void hf_sei_recovery(hf_sei *t, int size) __asm__("FUN_08257580");
extern "C" void hf_sei_marking_rep(hf_sei *t, int size) __asm__("FUN_082575e0");

void hf_sei_pan_scan(hf_sei *t, int size)
{
    t->ps_id = hf_bs_ue(t->bs);
    t->ps_cancel = hf_bs_un(t->bs, 1);
    if (!t->ps_cancel) {
        t->ps_cnt = hf_bs_ue(t->bs);
        for (int i = 0; i <= t->ps_cnt; i++) {
            t->ps_left[i] = hf_bs_se(t->bs);
            t->ps_right[i] = hf_bs_se(t->bs);
            t->ps_top[i] = hf_bs_se(t->bs);
            t->ps_bottom[i] = hf_bs_se(t->bs);
        }
        t->ps_period = hf_bs_ue(t->bs);
    }
}

void hf_sei_filler(hf_sei *t, int size)
{
    for (int i = 0; i < size; i++)
        hf_bs_put(t->bs, 8, 0xff);
}

void hf_sei_ud_reg(hf_sei *t, int size)
{
    int i;
    t->country = hf_bs_read8(t->bs);
    if (t->country == 0xff) {
        t->country_ext = hf_bs_read8(t->bs);
        i = 2;
    } else
        i = 1;
    do {
        t->ud_byte = hf_bs_read8(t->bs);
    } while (++i < size);
}

void hf_sei_ud_unreg(hf_sei *t, int size)
{
    t->uuid = hf_bs_un(t->bs, 128);
    for (int i = 16; i < size; i++)
        t->ud_unreg = hf_bs_read8(t->bs);
}

void hf_sei_recovery(hf_sei *t, int size)
{
    t->recovery_cnt = hf_bs_ue(t->bs);
    t->exact_match = hf_bs_un(t->bs, 1);
    t->broken_link = hf_bs_un(t->bs, 1);
    t->changing_sg = hf_bs_un(t->bs, 2);
}

void hf_sei_marking_rep(hf_sei *t, int size)
{
    t->orig_idr = hf_bs_un(t->bs, 1);
    t->orig_frame_num = hf_bs_ue(t->bs);
    if (!t->frame_mbs_only) {
        t->field_flag = hf_bs_un(t->bs, 1);
        if (t->field_flag)
            t->bottom_field = hf_bs_un(t->bs, 1);
    }
}
