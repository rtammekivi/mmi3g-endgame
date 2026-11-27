/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 __cxa_allocate_exception=0x08045c00 __cxa_throw=0x080458e8 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");

extern "C" void _ZdlPv(void *p);

struct FqIo {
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
    virtual int Ctl(int op, int a, void *in, void *out);
};

struct FqIoUser {
    void *vt;
    int x4[3];
    FqIo *io;
    int x14[2];
    int arg;
    void IoCtl() throw(int);
};

void FqIoUser::IoCtl() throw(int)
{
    long long out;
    int r = io->Ctl(4, 0, &arg, &out);
    if (r < 0)
        throw r;
}
extern "C" void FUN_08198b00(void)
    __attribute__((alias("_ZN8FqIoUser5IoCtlEv")));

struct FqBase0 {
    void *vt;
};

void fq_base0_dtor(FqBase0 *p)
{
    p->vt = (void *)0x082b836c;
}

void fq_base0_ddtor(FqBase0 *p)
{
    p->vt = (void *)0x082b836c;
    _ZdlPv(p);
}
