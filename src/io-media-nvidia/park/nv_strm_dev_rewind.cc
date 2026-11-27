/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

struct FqSrc {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Seek(int a, int b, int c);
};

struct FqDevice {
    void *vt;
    int x4[3];
    FqSrc *src;
};

extern char fq_dev_vtbl __asm__("d_082b94e4");

void fq_base_ctor(FqDevice *d) __asm__("FUN_081810c0");

struct FqDevV {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int m11();
    virtual int m12();
    virtual int m13();
    virtual int m14();
    virtual int Restart(int a, int b);
    int x4[3];
    FqSrc *src;
    int x14;
    int x18;
    int Rewind(int b, int c);
};

int FqDevV::Rewind(int b, int c)
{
    try {
        x18 = c;
        x14 = b;
        Restart(0, 0);
    } catch (int e) {
        return e;
    }
    return 0;
}
extern "C" int FUN_08198740(void) __attribute__((alias("_ZN6FqDevV6RewindEii")));
