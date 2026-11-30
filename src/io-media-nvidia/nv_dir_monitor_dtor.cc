/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082bc9b0");
extern const char nv_rc_fmt[] __asm__("s_082bc9d4");
extern const char nv_rc_file[] __asm__("s_082bc9f4");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_rc_fmt, nv_rc_file, l, s) && --*(volatile int *)0))

struct INvRefCount {
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned long m_ulRefCount;
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
};

struct INvDirectoryMonitor : INvRefCount {
};

struct CNvDirectoryMonitor : INvDirectoryMonitor, INvRefCountImpl {
    unsigned long AddRef() { return ++m_ulRefCount; }
    unsigned long Release()
    {
        unsigned long r = --m_ulRefCount;
        if (r == 0)
            delete this;
        return r;
    }
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV19CNvDirectoryMonitor, 0x082bca34");
__asm__(".set _ZTT19CNvDirectoryMonitor, 0x082bca78");
__asm__(".set _ZN19CNvDirectoryMonitorD0Ev, FUN_08230e00");
__asm__(".set _ZN19CNvDirectoryMonitorD1Ev, FUN_08230fc0");

extern char nv_dirmon_vt[] __asm__("_ZTV19CNvDirectoryMonitor");
template <int N> void *nv_dirmon_vtref() { return nv_dirmon_vt; }
template void *nv_dirmon_vtref<0>();
