/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN15INvRefCountImplD1Ev=FUN_080ac2e0,_ZN15INvRefCountImplD0Ev=FUN_080ac400,_ZTv0_n20_N15INvRefCountImplD1Ev,_ZTv0_n20_N15INvRefCountImplD0Ev */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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

__asm__(".set _ZTV11INvRefCount, 0x082a689c - 8");
__asm__(".set _ZTV15INvRefCountImpl, 0x082a682c");
__asm__(".set _ZN15INvRefCountImplD1Ev, FUN_080ac2e0");
__asm__(".set _ZN15INvRefCountImplD0Ev, FUN_080ac400");
extern char rc_vt[] __asm__("_ZTV15INvRefCountImpl");
template <int N> void *rc_ref() { return rc_vt; }
template void *rc_ref<0>();
