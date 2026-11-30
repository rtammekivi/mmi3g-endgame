/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN10CNvCdDriveD2Ev=d_0837ab81,_ZN10CNvCdDriveD1Ev=d_0837ab8b,_ZN10CNvCdDriveD0Ev=d_0837ab95 */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char rc_expr[] __asm__("s_082a61cc");
extern const char rc_fmt[] __asm__("s_082a61f0");
extern const char rc_file[] __asm__("s_082a6210");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, rc_fmt, rc_file, l, s) && --*(volatile int *)0))

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned m_ulRefCount;
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, rc_expr, 134); }
};

struct ICdDrive : INvRefCount {
    virtual int f0() = 0;
    virtual int f1() = 0;
    virtual int f2() = 0;
    virtual int f3() = 0;
    virtual int f4() = 0;
    virtual int f5() = 0;
    virtual int f6() = 0;
    virtual int f7() = 0;
};

struct CNvCdDrive : ICdDrive, INvRefCountImpl {
    int x[5];
    char *m_buf;
    int AddRef();
    int Release();
    ~CNvCdDrive();
    int f0();
    int f1();
    int f2();
    int f3();
    int f4();
    int f5();
    int f6();
    int f7();
};

int cd_close(CNvCdDrive *d) __asm__("FUN_080aa440");

__asm__(".set _ZTV11INvRefCount, 0x082a689c - 8");
__asm__(".set _ZTV10CNvCdDrive, 0x082a612c");
__asm__(".set _ZTT10CNvCdDrive, 0x082a6190");
__asm__(".global FUN_080a9ea0\n.set FUN_080a9ea0, _ZN10CNvCdDriveD2Ev\n"
        ".global FUN_080aa080\n.set FUN_080aa080, _ZN10CNvCdDriveD1Ev\n"
        ".global FUN_080aa260\n.set FUN_080aa260, _ZN10CNvCdDriveD0Ev");

CNvCdDrive::~CNvCdDrive()
{
    cd_close(this);
    if (m_buf)
        delete[] m_buf;
}
