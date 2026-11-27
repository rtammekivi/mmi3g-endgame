/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct hf_bits;
unsigned int hf_bs_peek8(hf_bits *b) __asm__("FUN_081dabe0");
unsigned int hf_bs_read8(hf_bits *b) __asm__("FUN_081daf60");
unsigned int hf_bs_un(hf_bits *b, unsigned char n) __asm__("FUN_081dafa0");
int hf_bs_put(hf_bits *b, unsigned char n, unsigned int v) __asm__("FUN_081db000");
unsigned int hf_bs_ue(hf_bits *b) __asm__("FUN_081db060");
int hf_bs_aligned(hf_bits *b) __asm__("FUN_081db240");
extern "C" void *memset(void *, int, unsigned) throw();

struct CImplSeiVui;

extern "C" void hf_sei0(CImplSeiVui *, int) __asm__("FUN_08257040");
extern "C" void hf_sei1(CImplSeiVui *, int) __asm__("FUN_08257140");
extern "C" void hf_sei2(CImplSeiVui *, int) __asm__("FUN_082573c0");
extern "C" void hf_sei3(CImplSeiVui *, int) __asm__("FUN_08257460");
extern "C" void hf_sei4(CImplSeiVui *, int) __asm__("FUN_082574a0");
extern "C" void hf_sei5(CImplSeiVui *, int) __asm__("FUN_08257520");
extern "C" void hf_sei6(CImplSeiVui *, int) __asm__("FUN_08257580");
extern "C" void hf_sei7(CImplSeiVui *, int) __asm__("FUN_082575e0");
extern "C" void hf_sei8(CImplSeiVui *, int) __asm__("FUN_08257660");
extern "C" void hf_sei9(CImplSeiVui *, int) __asm__("FUN_082578e0");
extern "C" void hf_sei10(CImplSeiVui *, int) __asm__("FUN_08257960");
extern "C" void hf_sei11(CImplSeiVui *, int) __asm__("FUN_08257a00");
extern "C" void hf_sei12(CImplSeiVui *, int) __asm__("FUN_08257a80");
extern "C" void hf_sei13(CImplSeiVui *, int) __asm__("FUN_08257b80");
extern "C" void hf_sei14(CImplSeiVui *, int) __asm__("FUN_08257ba0");
extern "C" void hf_sei15(CImplSeiVui *, int) __asm__("FUN_08257bc0");
extern "C" void hf_sei16(CImplSeiVui *, int) __asm__("FUN_08257be0");
extern "C" void hf_sei17(CImplSeiVui *, int) __asm__("FUN_08257c20");
extern "C" void hf_sei18(CImplSeiVui *, int) __asm__("FUN_08257c40");
extern "C" void hf_sei19(CImplSeiVui *, int) __asm__("FUN_08257d00");
extern "C" void hf_sei20(CImplSeiVui *, int) __asm__("FUN_08257f40");
extern "C" void hf_sei21(CImplSeiVui *, int) __asm__("FUN_08257fc0");
extern "C" void hf_sei_reserved(CImplSeiVui *, int) __asm__("FUN_08258060");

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

    int message(int a);
    int payload(int type, int size);
};

int CImplSeiVui::message(int a)
{
    int type = 0;
    unsigned int b;

    arg = a;
    while ((b = hf_bs_peek8(bs)) == 0xff) {
        hf_bs_put(bs, 8, b);
        type += b;
    }
    type += hf_bs_read8(bs);
    int size = 0;
    while ((b = hf_bs_peek8(bs)) == 0xff) {
        hf_bs_put(bs, 8, b);
        size += b;
    }
    size += hf_bs_read8(bs);
    return payload(type, size);
}

int CImplSeiVui::payload(int type, int size)
{
    switch (type) {
    case 0: hf_sei0(this, size); break;
    case 1: hf_sei1(this, size); break;
    case 2: hf_sei2(this, size); break;
    case 3: hf_sei3(this, size); break;
    case 4: hf_sei4(this, size); break;
    case 5: hf_sei5(this, size); break;
    case 6: hf_sei6(this, size); break;
    case 7: hf_sei7(this, size); break;
    case 8: hf_sei8(this, size); break;
    case 9: hf_sei9(this, size); break;
    case 10: hf_sei10(this, size); break;
    case 11: hf_sei11(this, size); break;
    case 12: hf_sei12(this, size); break;
    case 13: hf_sei13(this, size); break;
    case 14: hf_sei14(this, size); break;
    case 15: hf_sei15(this, size); break;
    case 16: hf_sei16(this, size); break;
    case 17: hf_sei17(this, size); break;
    case 18: hf_sei18(this, size); break;
    case 19: hf_sei19(this, size); break;
    case 20: hf_sei20(this, size); break;
    case 21: hf_sei21(this, size); break;
    default: hf_sei_reserved(this, size); break;
    }
    if (!hf_bs_aligned(bs)) {
        hf_bs_put(bs, 1, 1);
        while (!hf_bs_aligned(bs))
            hf_bs_put(bs, 1, 0);
    }
    return type;
}

extern "C" void hf_sei_init(CImplSeiVui *t, hf_bits *bs)
{
    memset((char *)t + 0xbcc, 0, 0x21c);
    memset((char *)t + 12, 0, 0xbc0);
    t->bs = bs;
}

extern "C" void hf_sei0(CImplSeiVui *t, int size)
{
    t->sps_id = hf_bs_ue(t->bs);
    hf_hrd *h = &t->nal_hrd;
    t->nal_bp = h->present == 1;
    if (t->nal_bp) {
        for (int i = 0; i <= t->cpb_cnt; i++) {
            t->init_delay[i] = hf_bs_un(t->bs, h->delay_len + 1);
            t->init_offset[i] = hf_bs_un(t->bs, h->delay_len + 1);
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

extern "C" void FUN_08257000(void) __attribute__((alias("hf_sei_init")));
extern "C" void FUN_08256b80(void) __attribute__((alias("_ZN11CImplSeiVui7messageEi")));
