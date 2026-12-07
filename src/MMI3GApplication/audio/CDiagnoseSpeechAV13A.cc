/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9R08609e88C1EPKv=0x08609b84 _ZN9R08609eacC1EPKv=0x08609b84 _ZN9R08605adcC1Ess=0x08084d62 _ZN9R0860a2c4C1Ess=0x08084d62 */

struct R08605adc {
    R08605adc(short a, short b);
    short m_[3];
};

struct R0860a2c4 {
    R0860a2c4(short a, short b);
    short m_[3];
};

struct R08609e88 {
    R08609e88(const void *);
    ~R08609e88();
    int m_;
};

struct R08609eac {
    R08609eac(const void *);
    ~R08609eac();
    int m_;
};

struct S08605adc {
    R08605adc get() __asm__("FUN_08605adc");
};

struct S0860a2c4 {
    R0860a2c4 get() __asm__("FUN_0860a2c4");
};

struct S08609e88 {
    int m_0;
    int m_4;
    R08609e88 get() __asm__("FUN_08609e88");
};

struct S08609eac {
    int m_0;
    int m_4;
    R08609eac get() __asm__("FUN_08609eac");
};

R08605adc S08605adc::get()
{
    return R08605adc(0, 1);
}

R0860a2c4 S0860a2c4::get()
{
    return R0860a2c4(0, 4);
}

R08609e88 S08609e88::get()
{
    return R08609e88(&m_4);
}

R08609eac S08609eac::get()
{
    return R08609eac(&m_4);
}
