/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned n) __asm__("memset");

struct he_conv;
he_conv *he_conv_new() __asm__("FUN_08285280");

typedef void he_fn();
he_fn he_op_08289340 __asm__("FUN_08289340");
he_fn he_op_08289500 __asm__("FUN_08289500");
he_fn he_op_082896a0 __asm__("FUN_082896a0");
he_fn he_op_08289820 __asm__("FUN_08289820");
he_fn he_op_082899c0 __asm__("FUN_082899c0");
he_fn he_op_08289b20 __asm__("FUN_08289b20");
he_fn he_op_08289dc0 __asm__("FUN_08289dc0");
he_fn he_op_08289e20 __asm__("FUN_08289e20");
he_fn he_op_0828a0e0 __asm__("FUN_0828a0e0");
he_fn he_op_0828a240 __asm__("FUN_0828a240");
he_fn he_op_0828a2a0 __asm__("FUN_0828a2a0");
he_fn he_op_0828a2e0 __asm__("FUN_0828a2e0");
he_fn he_op_0828a340 __asm__("FUN_0828a340");
he_fn he_op_0828a4a0 __asm__("FUN_0828a4a0");
he_fn he_op_0828a740 __asm__("FUN_0828a740");
he_fn he_op_0828a7a0 __asm__("FUN_0828a7a0");
he_fn he_op_08287a20 __asm__("FUN_08287a20");
he_fn he_op_08287aa0 __asm__("FUN_08287aa0");
he_fn he_op_08287bc0 __asm__("FUN_08287bc0");
he_fn he_op_08287c20 __asm__("FUN_08287c20");
he_fn he_op_08287de0 __asm__("FUN_08287de0");
he_fn he_op_08287f20 __asm__("FUN_08287f20");
he_fn he_op_08288080 __asm__("FUN_08288080");
he_fn he_op_082881c0 __asm__("FUN_082881c0");
he_fn he_op_082883e0 __asm__("FUN_082883e0");
he_fn he_op_08287b20 __asm__("FUN_08287b20");
he_fn he_op_08287b40 __asm__("FUN_08287b40");
he_fn he_op_08287b80 __asm__("FUN_08287b80");
he_fn he_op_08287d20 __asm__("FUN_08287d20");
he_fn he_op_08288320 __asm__("FUN_08288320");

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
    int f4;
    int f8;
    char slots[0x90];
    char pad9c[0xb4 - 0x9c];
    he_op ops[30];
    char x1a4[0x190];
    char pad334[0x33c - 0x334];
    int n;
    void *buf;
    char pad344[0x358 - 0x344];
    he_conv *conv;
};

ddsp_c::ddsp_c() : conv(he_conv_new())
{
    n = 0;
    buf = 0;
    f4 = 0;
    f8 = 0;
    memset(slots, 0, sizeof slots);
    memset(x1a4, 0, sizeof x1a4);
    ops[0].f = he_op_08289340;
    ops[0].a = 0;
    ops[1].f = he_op_08289500;
    ops[1].a = 0;
    ops[2].f = he_op_082896a0;
    ops[2].a = 0;
    ops[3].f = he_op_08289820;
    ops[3].a = 0;
    ops[4].f = he_op_082899c0;
    ops[4].a = 0;
    ops[5].f = he_op_08289b20;
    ops[5].a = 0;
    ops[6].f = he_op_08289dc0;
    ops[6].a = 0;
    ops[7].f = he_op_08289e20;
    ops[7].a = 0;
    ops[8].f = he_op_0828a0e0;
    ops[8].a = 0;
    ops[9].f = he_op_0828a240;
    ops[9].a = 0;
    ops[10].f = he_op_0828a2a0;
    ops[10].a = 0;
    ops[11].f = he_op_0828a2e0;
    ops[11].a = 0;
    ops[12].f = he_op_0828a340;
    ops[12].a = 0;
    ops[13].f = he_op_0828a4a0;
    ops[13].a = 0;
    ops[14].f = he_op_0828a740;
    ops[14].a = 0;
    ops[15].f = he_op_0828a7a0;
    ops[15].a = 0;
    ops[16].f = he_op_08287a20;
    ops[16].a = 0;
    ops[17].f = he_op_08287aa0;
    ops[17].a = 0;
    ops[18].f = he_op_08287bc0;
    ops[18].a = 0;
    ops[19].f = he_op_08287c20;
    ops[19].a = 0;
    ops[20].f = he_op_08287de0;
    ops[20].a = 0;
    ops[21].f = he_op_08287f20;
    ops[21].a = 0;
    ops[22].f = he_op_08288080;
    ops[22].a = 0;
    ops[23].f = he_op_082881c0;
    ops[23].a = 0;
    ops[24].f = he_op_082883e0;
    ops[24].a = 0;
    ops[25].f = he_op_08287b20;
    ops[25].a = 0;
    ops[26].f = he_op_08287b40;
    ops[26].a = 0;
    ops[27].f = he_op_08287b80;
    ops[27].a = 0;
    ops[28].f = he_op_08287d20;
    ops[28].a = 0;
    ops[29].f = he_op_08288320;
    ops[29].a = 0;
}

__asm__(".set _ZTV6ddsp_i, d_082bf962 + 2\n\t"
        ".set _ZTV6ddsp_c, d_082bfa01 + 3\n\t"
        ".global FUN_082524c0\n\t"
        ".global FUN_08252760\n\t"
        ".set FUN_082524c0, _ZN6ddsp_cC2Ev\n\t"
        ".set FUN_08252760, _ZN6ddsp_cC1Ev");
