/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: memset=0x08045954 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 */
extern "C" void *memset(void *, int, unsigned int);
void *hd_new_a() __asm__("FUN_08285280");
void *hd_new_b() __asm__("FUN_08286280");

struct ddsp_i {
    virtual void key();
    virtual ~ddsp_i() {}
};

struct CNvH264PredVP1DXVA2 : ddsp_i {
    virtual void key2();
    int m4;
    char pad8[20 - 8];
    int m20;
    int m24;
    char pad28[40 - 28];
    char m40[68];
    char pad108[120 - 108];
    void *m120;
    void *out;
    void *conv;
    int m132[5];
    char pad152[0x228 - 152];

    CNvH264PredVP1DXVA2();
};

ddsp_i *hd_vp1_dxva2_create(void *out) __asm__("FUN_0824da60");
ddsp_i *hd_vp1_dxva2_create(void *out)
{
    CNvH264PredVP1DXVA2 *p = new CNvH264PredVP1DXVA2;
    p->out = out;
    return p;
}

CNvH264PredVP1DXVA2::CNvH264PredVP1DXVA2()
{
    m120 = hd_new_a();
    conv = hd_new_b();
    m4 = -1;
    m24 = -1;
    m20 = 1;
    memset(m40, 0, sizeof m40);
    m132[2] = 0;
    m132[1] = 0;
    m132[0] = 0;
    m132[4] = 0;
    m132[3] = 0;
}

__asm__(".set _ZTV6ddsp_i, d_082bf962 + 2\n\t"
        ".set _ZTV19CNvH264PredVP1DXVA2, 0x082bf908\n\t"
        ".global FUN_0824db40\n\t"
        ".global FUN_0824dc40\n\t"
        ".set FUN_0824db40, _ZN19CNvH264PredVP1DXVA2C2Ev\n\t"
        ".set FUN_0824dc40, _ZN19CNvH264PredVP1DXVA2C1Ev");
