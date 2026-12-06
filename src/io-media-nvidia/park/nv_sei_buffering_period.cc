/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_bits;
unsigned int hf_bs_un(hf_bits *b, unsigned char n) __asm__("FUN_081dafa0");
unsigned int hf_bs_ue(hf_bits *b) __asm__("FUN_081db060");

struct CImplSeiVui;

extern "C" void hf_sei0(CImplSeiVui *, int) __asm__("FUN_08257040");

struct hf_hrd {
    int a0;
    int a4;
    unsigned char delay_len;
    char p9[44 - 9];
    long present;
};

struct CImplSeiVui {
    int vptr;
    int f4;
    hf_bits *bs;
    char z0[0x780 - 12];
    unsigned int init_delay[32];
    unsigned int init_offset[32];
    char p880[0xa30 - 0x880];
    int nal_bp;
    char pa34[0xb08 - 0xa34];
    unsigned int sps_id;
    char pb0c[0xbc8 - 0xb0c];
    int vcl_bp;
    char pbcc[0xcf0 - 0xbcc];
    int cpb_cnt;
    char pcf4[0xd7c - 0xcf4];
    hf_hrd nal_hrd;
    hf_hrd vcl_hrd;
    char pddc[0xde8 - 0xddc];
    int arg;

};

extern "C" void hf_sei0(CImplSeiVui *t, int size)
{
    t->sps_id = hf_bs_ue(t->bs);
    hf_hrd *h = &t->nal_hrd;
    t->nal_bp = h->present == 1;
    if (t->nal_bp) {
        for (int i = 0; i <= t->cpb_cnt; i++) {
            t->init_delay[i] = hf_bs_un(t->bs, (&t->nal_hrd)->delay_len + 1);
            t->init_offset[i] = hf_bs_un(t->bs, (&t->nal_hrd)->delay_len + 1);
        }
    }
    t->vcl_bp = t->vcl_hrd.present == 1;
    if (t->vcl_bp) {
        for (int i = 0; i <= t->cpb_cnt; i++) {
            t->init_delay[i] = hf_bs_un(t->bs, t->nal_hrd.delay_len + 1);
            t->init_offset[i] = hf_bs_un(t->bs, t->nal_hrd.delay_len + 1);
        }
    }
}

