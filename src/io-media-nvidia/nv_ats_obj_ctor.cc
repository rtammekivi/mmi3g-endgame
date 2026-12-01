/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -lsda=_ZN4gp_XC2Ei=d_0837e518,_ZN4gp_XC1Ei=d_0837e520 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__("_ZTV4gp_A = 0x082bb684");
__asm__("_ZTV4gp_B = 0x082bb69c");
__asm__("_ZTV4gp_C = 0x082bb724");
__asm__("_ZTV5gp_A1 = 0x082bbda8");
__asm__("_ZTV5gp_B1 = 0x082c0bb4");
__asm__("_ZTV4gp_X = 0x082bbc3c");
__asm__(".set _ZN4gp_DC2Eii, FUN_08165e60");
__asm__(".set _ZN4gp_DD2Ev, FUN_08165fe0");

struct gp_shuffle {
    unsigned seed;
    unsigned n;
    unsigned char bits[16];
    void Seed() __asm__("FUN_08217260");
    gp_shuffle() { Seed(); }
};

struct gp_A {
    virtual void a0();
    ~gp_A() {}
};

struct gp_A1 : gp_A {
    virtual void a0();
    ~gp_A1() {}
};

struct gp_B {
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual ~gp_B() {}
};

struct gp_B1 : gp_B {
    virtual void b0();
    virtual ~gp_B1() {}
};

struct gp_C {
    virtual void c0();
    virtual void c1();
    virtual ~gp_C() {}
    gp_C(int c) : c4(c) {}
    const int c4;
};

struct gp_D {
    gp_D(int a = 0, int b = 0);
    virtual ~gp_D();
    char pad[0x7c];
};

struct gp_X : gp_A1, gp_B1, gp_C, gp_D {
    gp_X(int c);
    virtual ~gp_X() {}
    virtual void x0() {}
    virtual void x1() {}
    virtual void x2() {}
    virtual void x3() {}
    virtual void x4() {}
    virtual void x5() {}
    virtual void x6() {}
    virtual void x7() {}
    virtual void x8() {}
    virtual void x9() {}
    virtual void x10() {}
    virtual void x11() {}
    virtual void x12() {}
    virtual void x13() {}
    virtual void x14() {}
    virtual void x15() {}
    virtual void x16() {}
    virtual void x17() {}
    virtual void x18() {}
    virtual void x19() {}
    virtual void x20() {}
    virtual void x21() {}
    virtual void x22() {}
    virtual void x23() {}
    virtual void x24() {}
    virtual void x25() {}
    virtual void x26() {}
    virtual void x27() {}
    virtual void x28() {}
    virtual void x29() {}
    virtual void x30() {}
    virtual void x31() {}
    virtual void x32();
    gp_shuffle shuffle;
};

gp_X::gp_X(int c) : gp_C(c)
{
}

__asm__(".global FUN_0820c660\n.set FUN_0820c660, _ZN4gp_XC2Ei\n"
        ".global FUN_0820c7a0\n.set FUN_0820c7a0, _ZN4gp_XC1Ei");
