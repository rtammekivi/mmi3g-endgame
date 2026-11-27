/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: memset=0x08045954 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 */
extern "C" void *memset(void *, int, unsigned int);
void *hd_new_a() __asm__("FUN_08285280");
void *hd_new_b() __asm__("FUN_08286280");

struct hd_ring {
    int base, id, wr, avail, cnt, f20, f24, pos, size;
};

struct ddsp_i {
    virtual void key();
    virtual ~ddsp_i() {}
};

struct CNvH264PredVP1 : ddsp_i {
    virtual void key2();
    unsigned m4, m8;
    hd_ring ring[4];
    short *m156;
    unsigned char *m160;
    void *m164;
    void *m168;
    void *m172;
    int m176, m180, m184;
    int m188, m192;
    char m196[0x190];
    char pad354[0x25c - 0x254];
    int hist[5];
    void *m270;

    CNvH264PredVP1();
};

ddsp_i *hd_vp1_create(void *out) __asm__("FUN_0824fe40");
ddsp_i *hd_vp1_create(void *out)
{
    CNvH264PredVP1 *p = new CNvH264PredVP1;
    p->m172 = out;
    return p;
}

CNvH264PredVP1::CNvH264PredVP1()
{
    m168 = hd_new_a();
    m270 = hd_new_b();
    m4 = 0;
    m8 = 0;
    memset(ring, 0, sizeof ring);
    memset(m196, 0, sizeof m196);
    hist[2] = 0;
    hist[1] = 0;
    hist[0] = 0;
    hist[4] = 0;
    hist[3] = 0;
}

__asm__(".set _ZTV6ddsp_i, d_082bf962 + 2\n\t"
        ".set _ZTV14CNvH264PredVP1, d_082bf9ac\n\t"
        ".global FUN_0824ff20\n\t"
        ".global FUN_08250040\n\t"
        ".set FUN_0824ff20, _ZN14CNvH264PredVP1C2Ev\n\t"
        ".set FUN_08250040, _ZN14CNvH264PredVP1C1Ev");
