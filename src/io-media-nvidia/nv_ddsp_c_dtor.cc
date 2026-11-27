/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
void mp4_free(void *p) __asm__("FUN_0816ff20");

struct he_conv {
    int x;
};

struct ddsp_i {
    virtual void key();
    virtual ~ddsp_i() {}
};

struct ddsp_c : ddsp_i {
    virtual void key2();
    ~ddsp_c();
    char pad[0x340 - 4];
    void *buf;
    char pad344[0x358 - 0x344];
    he_conv *conv;
};

ddsp_c::~ddsp_c()
{
    if (buf)
        mp4_free(buf);
    delete conv;
}

__asm__(".set _ZTV6ddsp_i, d_082bf962 + 2\n\t"
        ".set _ZTV6ddsp_c, d_082bfa01 + 3\n\t"
        ".global FUN_08252a00\n\t"
        ".global FUN_08252ae0\n\t"
        ".global FUN_08252bc0\n\t"
        ".set FUN_08252a00, _ZN6ddsp_cD2Ev\n\t"
        ".set FUN_08252ae0, _ZN6ddsp_cD1Ev\n\t"
        ".set FUN_08252bc0, _ZN6ddsp_cD0Ev");
