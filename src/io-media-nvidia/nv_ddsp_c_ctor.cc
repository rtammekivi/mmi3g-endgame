/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned n) __asm__("memset");

struct he_conv;
he_conv *he_conv_new() __asm__("FUN_08285280");

typedef void he_fn();

struct he_op {
    he_fn *f;
    int a;
};

struct ddsp_i {
    virtual void key();
    virtual ~ddsp_i() {}
};

struct ddsp_c : ddsp_i {
    virtual void key2();
    ddsp_c();
    void he_op_08289340() __asm__("FUN_08289340");
    void he_op_08289500() __asm__("FUN_08289500");
    void he_op_082896a0() __asm__("FUN_082896a0");
    void he_op_08289820() __asm__("FUN_08289820");
    void he_op_082899c0() __asm__("FUN_082899c0");
    void he_op_08289b20() __asm__("FUN_08289b20");
    void he_op_08289dc0() __asm__("FUN_08289dc0");
    void he_op_08289e20() __asm__("FUN_08289e20");
    void he_op_0828a0e0() __asm__("FUN_0828a0e0");
    void he_op_0828a240() __asm__("FUN_0828a240");
    void he_op_0828a2a0() __asm__("FUN_0828a2a0");
    void he_op_0828a2e0() __asm__("FUN_0828a2e0");
    void he_op_0828a340() __asm__("FUN_0828a340");
    void he_op_0828a4a0() __asm__("FUN_0828a4a0");
    void he_op_0828a740() __asm__("FUN_0828a740");
    void he_op_0828a7a0() __asm__("FUN_0828a7a0");
    void he_op_08287a20() __asm__("FUN_08287a20");
    void he_op_08287aa0() __asm__("FUN_08287aa0");
    void he_op_08287bc0() __asm__("FUN_08287bc0");
    void he_op_08287c20() __asm__("FUN_08287c20");
    void he_op_08287de0() __asm__("FUN_08287de0");
    void he_op_08287f20() __asm__("FUN_08287f20");
    void he_op_08288080() __asm__("FUN_08288080");
    void he_op_082881c0() __asm__("FUN_082881c0");
    void he_op_082883e0() __asm__("FUN_082883e0");
    void he_op_08287b20() __asm__("FUN_08287b20");
    void he_op_08287b40() __asm__("FUN_08287b40");
    void he_op_08287b80() __asm__("FUN_08287b80");
    void he_op_08287d20() __asm__("FUN_08287d20");
    void he_op_08288320() __asm__("FUN_08288320");
    int f4;
    int f8;
    char slots[0x90];
    char pad9c[0xb4 - 0x9c];
    void (ddsp_c::*ops[16])();
    void (ddsp_c::*pred[14])();
    char x1a4[0x190];
    char pad334[0x33c - 0x334];
    int n;
    void *buf;
    char pad344[0x358 - 0x344];
    he_conv *conv;
};

ddsp_c::ddsp_c() : conv(he_conv_new())
{
    f4 = 0;
    f8 = 0;
    n = 0;
    buf = 0;
    memset(slots, 0, sizeof slots);
    memset(x1a4, 0, sizeof x1a4);
    ops[0] = &ddsp_c::he_op_08289340;
    ops[1] = &ddsp_c::he_op_08289500;
    ops[2] = &ddsp_c::he_op_082896a0;
    ops[3] = &ddsp_c::he_op_08289820;
    ops[4] = &ddsp_c::he_op_082899c0;
    ops[5] = &ddsp_c::he_op_08289b20;
    ops[6] = &ddsp_c::he_op_08289dc0;
    ops[7] = &ddsp_c::he_op_08289e20;
    ops[8] = &ddsp_c::he_op_0828a0e0;
    ops[9] = &ddsp_c::he_op_0828a240;
    ops[10] = &ddsp_c::he_op_0828a2a0;
    ops[11] = &ddsp_c::he_op_0828a2e0;
    ops[12] = &ddsp_c::he_op_0828a340;
    ops[13] = &ddsp_c::he_op_0828a4a0;
    ops[14] = &ddsp_c::he_op_0828a740;
    ops[15] = &ddsp_c::he_op_0828a7a0;
    pred[0] = &ddsp_c::he_op_08287a20;
    pred[1] = &ddsp_c::he_op_08287aa0;
    pred[9] = &ddsp_c::he_op_08287b20;
    pred[10] = &ddsp_c::he_op_08287b40;
    pred[11] = &ddsp_c::he_op_08287b80;
    pred[2] = &ddsp_c::he_op_08287bc0;
    pred[3] = &ddsp_c::he_op_08287c20;
    pred[12] = &ddsp_c::he_op_08287d20;
    pred[4] = &ddsp_c::he_op_08287de0;
    pred[5] = &ddsp_c::he_op_08287f20;
    pred[6] = &ddsp_c::he_op_08288080;
    pred[7] = &ddsp_c::he_op_082881c0;
    pred[13] = &ddsp_c::he_op_08288320;
    pred[8] = &ddsp_c::he_op_082883e0;
}

__asm__(".set _ZTV6ddsp_i, d_082bf962 + 2\n\t"
        ".set _ZTV6ddsp_c, d_082bfa01 + 3\n\t"
        ".global FUN_082524c0\n\t"
        ".global FUN_08252760\n\t"
        ".set FUN_082524c0, _ZN6ddsp_cC2Ev\n\t"
        ".set FUN_08252760, _ZN6ddsp_cC1Ev");
