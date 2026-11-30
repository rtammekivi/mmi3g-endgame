/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct sr_lock {
    int d[2];
    sr_lock(void *m) throw();
    ~sr_lock() throw();
};
__asm__(".set _ZN7sr_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7sr_lockD1Ev, FUN_08165740");

struct sr_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int *get();
};

struct sr_owner {
    virtual void v0();
    virtual void v1();
    virtual sr_title *title();
};

void sr_angle_changed(int *t, int n) __asm__("FUN_082067c0");
void sr_button_changed(int *t, int n) __asm__("FUN_082068e0");

enum sr_e2 { SR_E0, SR_E1, SR_E2, SR_E3 };

struct sr_kara {
    bool k0;
    bool k1;
    bool k2;
    bool k3;
    bool k4;
    bool k5;
};

struct sr_cfg {
    int x0;
    int lang;
    sr_kara kara;
    int country;
    int level;
    int video;
    bool a44;
    sr_e2 a48;
    bool a52;
    bool a56;
    bool a60;
    bool a64;
    sr_e2 a68;
    bool a72;
    bool a76;
    unsigned short alang;
    unsigned short p82;
    int alang_ext;
    unsigned short slang;
    unsigned short p8a;
    int slang_ext;
    unsigned char region;
};

struct sr_a {
    unsigned short s0;
    struct sr_a1 {
        unsigned short astn : 4;
    } w1;
    struct sr_a2 {
        unsigned short spstn : 6;
        unsigned short spdisp : 1;
    } w2;
    struct sr_a3 {
        unsigned short agln : 4;
    } w3;
    struct sr_a4 {
        unsigned short ttn : 7;
    } w4;
    struct sr_a5 {
        unsigned short vts_ttn : 7;
    } w5;
    struct sr_a6 {
        unsigned short pgcn : 15;
    } w6;
    struct sr_a7 {
        unsigned short ptt : 10;
    } w7;
    struct sr_a8 {
        unsigned short : 10;
        unsigned short hl : 6;
    } w8;
    unsigned short timer;
    struct sr_a10 {
        unsigned short tpgcn : 15;
    } w10;
    struct sr_a11 {
        unsigned short : 2;
        unsigned short k3 : 1;
        unsigned short k4 : 1;
        unsigned short k5 : 1;
        unsigned short : 5;
        unsigned short k0 : 1;
        unsigned short k1 : 1;
        unsigned short k2 : 1;
    } w11;
    unsigned short country;
    struct sr_a13 {
        unsigned short level : 4;
    } w13;
    struct sr_a14 {
        unsigned short : 8;
        unsigned short vid_a : 2;
        unsigned short vid_b : 2;
    } w14;
    struct sr_a15 {
        unsigned short : 2;
        unsigned short c2 : 1;
        unsigned short c3 : 1;
        unsigned short c4 : 2;
        unsigned short c6 : 1;
        unsigned short c7 : 1;
        unsigned short : 2;
        unsigned short c10 : 1;
        unsigned short c11 : 1;
        unsigned short c12 : 2;
        unsigned short c14 : 1;
    } w15;
    unsigned short alang;
    struct sr_a17 {
        unsigned short alang_ext : 8;
    } w17;
    unsigned short slang;
    struct sr_a19 {
        unsigned short slang_ext : 8;
    } w19;
    struct sr_a20 {
        unsigned short region : 8;
    } w20;
};

struct sr_b {
    unsigned short s0;
    struct sr_b1 {
        unsigned short : 8;
        unsigned short f1 : 1;
    } w1;
    unsigned short pad2[5];
    struct sr_b7 {
        unsigned short f7 : 7;
    } w7;
    unsigned short pad8[13];
    struct sr_b21 {
        unsigned short f21 : 4;
    } w21;
    struct sr_b22 {
        unsigned short f22 : 7;
    } w22;
    struct sr_b23 {
        unsigned short f23 : 7;
    } w23;
    struct sr_b24 {
        unsigned short f24 : 7;
        unsigned short : 1;
        unsigned short f24h : 7;
    } w24;
};

struct sr_base {
    virtual void d0();
};

struct CSprm : sr_base, sr_owner {
    int x8;
    unsigned short sprm[26];
    char x64[48];
    char mtx[8];

    unsigned short get(int i) __asm__("FUN_082607e0");
    void reset() __asm__("FUN_08260800");
    void load(const sr_cfg *const c) __asm__("FUN_082608a0");
    void set_lang(unsigned short v);
    unsigned short lang();
    void set_astn(int v) __asm__("FUN_08260a20");
    int astn() __asm__("FUN_08260a40");
    void set_sp(int n, bool d) __asm__("FUN_08260a60");
    void set_spstn(int v) __asm__("FUN_08260aa0");
    int spstn() __asm__("FUN_08260ac0");
    void set_spdisp(bool v) __asm__("FUN_08260ae0");
    bool spdisp() __asm__("FUN_08260b00");
    void set_agln(int v) __asm__("FUN_08260b20");
    int agln() __asm__("FUN_08260b80");
    void set_ttn(int v) __asm__("FUN_08260ba0");
    int ttn() __asm__("FUN_08260bc0");
    void set_vts_ttn(int v) __asm__("FUN_08260be0");
    int vts_ttn();
    void set_pgcn(int v) __asm__("FUN_08260c20");
    int pgcn() __asm__("FUN_08260c40");
    void set_ptt(int v) __asm__("FUN_08260c60");
    int ptt();
    void set_hl(int v) __asm__("FUN_08260ca0");
    int hl() __asm__("FUN_08260d00");
    void set_timer(int t, int pgcn) __asm__("FUN_08260d20");
    void set_kara(const sr_kara *k) __asm__("FUN_08260d80");
    void set_country(unsigned short v);
    unsigned short country();
    void set_level(int v) __asm__("FUN_08260e40");
    int level() __asm__("FUN_08260e60");
    void set_vid_a(int v) __asm__("FUN_08260e80");
    int vid_a() __asm__("FUN_08260ea0");
    void set_vid_b(int v) __asm__("FUN_08260ec0");
    int vid_b() __asm__("FUN_08260f00");
    unsigned short alang() __asm__("FUN_08260f20");
    int alang_ext() __asm__("FUN_08260f40");
    unsigned short slang() __asm__("FUN_08260f60");
    int slang_ext() __asm__("FUN_08260f80");
    void set_region(int v) __asm__("FUN_08260fa0");
    int region();
    void b_set_s0(unsigned short v);
    unsigned short b_s0();
    void b_set_f1(int v);
    int b_f1();
    void b_set_f7(int v) __asm__("FUN_08261060");
    int b_f7();
    void b_set_f21(int v) __asm__("FUN_082610a0");
    int b_f21() __asm__("FUN_082610c0");
    void b_set_f22(int v);
    int b_f22();
    void b_set_f23(int v) __asm__("FUN_08261120");
    int b_f23();
    void b_set_f24(int v) __asm__("FUN_08261160");
    int b_f24();
    void b_set_f24h(int v) __asm__("FUN_082611a0");
    int b_f24h();
};

unsigned short CSprm::get(int i)
{
    return sprm[i];
}

void CSprm::reset()
{
    sr_lock l(mtx);
    sprm[1] = 15;
    sprm[2] = 62;
    sprm[3] = 1;
    sprm[4] = 1;
    sprm[5] = 1;
    sprm[6] = 1;
    sprm[7] = 1;
    sprm[8] = 0x400;
    sprm[9] = 0;
    sprm[11] = 0;
    sprm[12] = 0xffff;
    sprm[13] = 15;
    sprm[16] = 0xffff;
    sprm[17] = 0;
    sprm[18] = 0xffff;
    sprm[19] = 0;
}

void CSprm::load(const sr_cfg *const c)
{
    sprm[0] = c->lang;
    set_kara(&c->kara);
    sprm[12] = c->country;
    sprm[13] = c->level;
    set_vid_b(c->video);
    unsigned short *w = &sprm[15];
    *w = (*w & 0xbfff) | (unsigned short)(c->a44 << 14);
    *w = (*w & 0xcfff) | (unsigned short)(c->a48 << 12);
    *w = (*w & 0xf7ff) | (unsigned short)(c->a52 << 11);
    *w = (*w & 0xfbff) | (unsigned short)(c->a56 << 10);
    *w = (*w & 0xff7f) | (unsigned short)(c->a60 << 7);
    *w = (*w & 0xffbf) | (unsigned short)(c->a64 << 6);
    *w = (*w & 0xffcf) | (unsigned short)(c->a68 << 4);
    *w = (*w & 0xfff7) | (unsigned short)(c->a72 << 3);
    *w = (*w & 0xfffb) | (unsigned short)(c->a76 << 2);
    sprm[16] = c->alang;
    sprm[17] = c->alang_ext;
    sprm[18] = c->slang;
    sprm[19] = c->slang_ext;
    if (c->region)
        sprm[20] = 1 << (c->region - 1);
}

void CSprm::set_lang(unsigned short v)
{
    sprm[0] = v;
}

unsigned short CSprm::lang()
{
    return sprm[0];
}

void CSprm::set_astn(int v)
{
    sr_a::sr_a1 *w1 = (sr_a::sr_a1 *)&sprm[1];
    w1->astn = v;
}

int CSprm::astn()
{
    sr_a::sr_a1 *w1 = (sr_a::sr_a1 *)&sprm[1];
    return w1->astn;
}

void CSprm::set_sp(int n, bool d)
{
    set_spstn(n);
    set_spdisp(d);
}

void CSprm::set_spstn(int v)
{
    sr_a::sr_a2 *w2 = (sr_a::sr_a2 *)&sprm[2];
    w2->spstn = v;
}

int CSprm::spstn()
{
    sr_a::sr_a2 *w2 = (sr_a::sr_a2 *)&sprm[2];
    return w2->spstn;
}

void CSprm::set_spdisp(bool v)
{
    sprm[2] = (sprm[2] & ~0x40) | (unsigned short)(v << 6);
}

bool CSprm::spdisp()
{
    return sprm[2] >> 6 & 1;
}

void CSprm::set_agln(int v)
{
    unsigned short *w = &sprm[3];
    *w = (*w & ~15) | (v & 15);
    sr_angle_changed(title()->get(), v);
}

int CSprm::agln()
{
    sr_a::sr_a3 *w3 = (sr_a::sr_a3 *)&sprm[3];
    return w3->agln;
}

void CSprm::set_ttn(int v)
{
    sr_a::sr_a4 *w4 = (sr_a::sr_a4 *)&sprm[4];
    w4->ttn = v;
}

int CSprm::ttn()
{
    sr_a::sr_a4 *w4 = (sr_a::sr_a4 *)&sprm[4];
    return w4->ttn;
}

void CSprm::set_vts_ttn(int v)
{
    sr_a::sr_a5 *w5 = (sr_a::sr_a5 *)&sprm[5];
    w5->vts_ttn = v;
}

int CSprm::vts_ttn()
{
    sr_a::sr_a5 *w5 = (sr_a::sr_a5 *)&sprm[5];
    return w5->vts_ttn;
}

void CSprm::set_pgcn(int v)
{
    sprm[6] = (sprm[6] & 0x8000) | (v & 0x7fff);
}

int CSprm::pgcn()
{
    sr_a::sr_a6 *w6 = (sr_a::sr_a6 *)&sprm[6];
    return w6->pgcn;
}

void CSprm::set_ptt(int v)
{
    sprm[7] = (sprm[7] & 0xfc00) | (v & 0x3ff);
}

int CSprm::ptt()
{
    sr_a::sr_a7 *w7 = (sr_a::sr_a7 *)&sprm[7];
    return w7->ptt;
}

void CSprm::set_hl(int v)
{
    sprm[8] = (sprm[8] & 0x3ff) | (unsigned short)(v << 10);
    sr_button_changed(title()->get(), v);
}

int CSprm::hl()
{
    sr_a::sr_a8 *w8 = (sr_a::sr_a8 *)&sprm[8];
    return w8->hl;
}

void CSprm::set_timer(int t, int pgcn)
{
    sr_lock l(mtx);
    sprm[9] = t;
    sprm[10] = (sprm[10] & 0x8000) | (pgcn & 0x7fff);
}

void CSprm::set_kara(const sr_kara *const k)
{
    unsigned short *w = &sprm[11];
    *w = (*w & 0xfbff) | (unsigned short)(k->k0 << 10);
    *w = (*w & 0xf7ff) | (unsigned short)(k->k1 << 11);
    *w = (*w & 0xefff) | (unsigned short)(k->k2 << 12);
    *w = (*w & 0xfffb) | (unsigned short)(k->k3 << 2);
    *w = (*w & 0xfff7) | (unsigned short)(k->k4 << 3);
    *w = (*w & 0xffef) | (unsigned short)(k->k5 << 4);
}

void CSprm::set_country(unsigned short v)
{
    sprm[12] = v;
}

unsigned short CSprm::country()
{
    return sprm[12];
}

void CSprm::set_level(int v)
{
    sr_a::sr_a13 *w13 = (sr_a::sr_a13 *)&sprm[13];
    w13->level = v;
}

int CSprm::level()
{
    sr_a::sr_a13 *w13 = (sr_a::sr_a13 *)&sprm[13];
    return w13->level;
}

void CSprm::set_vid_a(int v)
{
    sprm[14] = (sprm[14] & 0xfcff) | (v & 3) << 8;
}

int CSprm::vid_a()
{
    sr_a::sr_a14 *w14 = (sr_a::sr_a14 *)&sprm[14];
    return w14->vid_a;
}

void CSprm::set_vid_b(int v)
{
    if (v == 0)
        sprm[14] = (sprm[14] & 0xf3ff) | 0xc00;
    else
        sprm[14] &= 0xf3ff;
}

int CSprm::vid_b()
{
    sr_a::sr_a14 *w14 = (sr_a::sr_a14 *)&sprm[14];
    return w14->vid_b;
}

unsigned short CSprm::alang()
{
    return sprm[16];
}

int CSprm::alang_ext()
{
    return sprm[17] & 0xff;
}

unsigned short CSprm::slang()
{
    return sprm[18];
}

int CSprm::slang_ext()
{
    return sprm[19] & 0xff;
}

void CSprm::set_region(int v)
{
    sprm[20] = (sprm[20] & 0xff00) | (unsigned char)v;
}

int CSprm::region()
{
    return sprm[20] & 0xff;
}

void CSprm::b_set_s0(unsigned short v)
{
    sprm[0] = v;
}

unsigned short CSprm::b_s0()
{
    return sprm[0];
}

void CSprm::b_set_f1(int v)
{
    sprm[1] = (sprm[1] & 0xfeff) | (v & 1) << 8;
}

int CSprm::b_f1()
{
    sr_b::sr_b1 *w1 = (sr_b::sr_b1 *)&sprm[1];
    return w1->f1;
}

void CSprm::b_set_f7(int v)
{
    sr_b::sr_b7 *w7 = (sr_b::sr_b7 *)&sprm[7];
    w7->f7 = v;
}

int CSprm::b_f7()
{
    sr_b::sr_b7 *w7 = (sr_b::sr_b7 *)&sprm[7];
    return w7->f7;
}

void CSprm::b_set_f21(int v)
{
    sr_b::sr_b21 *w21 = (sr_b::sr_b21 *)&sprm[21];
    w21->f21 = v;
}

int CSprm::b_f21()
{
    sr_b::sr_b21 *w21 = (sr_b::sr_b21 *)&sprm[21];
    return w21->f21;
}

void CSprm::b_set_f22(int v)
{
    sr_b::sr_b22 *w22 = (sr_b::sr_b22 *)&sprm[22];
    w22->f22 = v;
}

int CSprm::b_f22()
{
    sr_b::sr_b22 *w22 = (sr_b::sr_b22 *)&sprm[22];
    return w22->f22;
}

void CSprm::b_set_f23(int v)
{
    sr_b::sr_b23 *w23 = (sr_b::sr_b23 *)&sprm[23];
    w23->f23 = v;
}

int CSprm::b_f23()
{
    sr_b::sr_b23 *w23 = (sr_b::sr_b23 *)&sprm[23];
    return w23->f23;
}

void CSprm::b_set_f24(int v)
{
    sr_b::sr_b24 *w24 = (sr_b::sr_b24 *)&sprm[24];
    w24->f24 = v;
}

int CSprm::b_f24()
{
    sr_b::sr_b24 *w24 = (sr_b::sr_b24 *)&sprm[24];
    return w24->f24;
}

void CSprm::b_set_f24h(int v)
{
    sprm[24] = (sprm[24] & 0x80ff) | (unsigned short)((v & 127) << 8);
}

int CSprm::b_f24h()
{
    sr_b::sr_b24 *w24 = (sr_b::sr_b24 *)&sprm[24];
    return w24->f24h;
}
