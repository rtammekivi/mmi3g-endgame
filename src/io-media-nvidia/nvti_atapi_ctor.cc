/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082b7898");
extern const char nv_rc_fmt[] __asm__("s_082b78bc");
extern const char nv_rc_file[] __asm__("s_082b78dc");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_rc_fmt, nv_rc_file, l, s) && --*(volatile int *)0))

namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned m_ulRefCount;
    INvRefCountImpl() : m_ulRefCount(1) {}
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
    int AddRef();
    int Release();
};

struct INvAtapi : INvRefCount {
    virtual int Open(const char *path) = 0;
    virtual int Close() = 0;
    virtual int a6() = 0;
    virtual int a7() = 0;
    virtual int a8() = 0;
    virtual int a9() = 0;
    virtual int a10() = 0;
    virtual int a11() = 0;
};

struct CNvAtapiQnx : INvAtapi, INvRefCountImpl {
    CNvAtapiQnx();
    int AddRef();
    int Release();
    ~CNvAtapiQnx();
    int Open(const char *path);
    int Close();
    int a6();
    int a7();
    int a8();
    int a9();
    int a10();
    int a11();
    int fd;
    char path[0x114 - 16];
    void *mem;
    long mem_phys;
    int x11c;
    int retry_timeout;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV8INvAtapi, 0x082b7e9c");
__asm__(".set _ZTV11CNvAtapiQnx, 0x082b77f8");
__asm__(".set _ZTT11CNvAtapiQnx, 0x082b785c");
__asm__(".set _ZN11CNvAtapiQnx5CloseEv, FUN_0817ca20");
__asm__(".global FUN_0817c0e0\n.set FUN_0817c0e0, _Z18nvti_atapi_qnx_newPP8INvAtapi");
__asm__(".global FUN_0817c4a0\n.set FUN_0817c4a0, _ZN11CNvAtapiQnxD1Ev");
__asm__(".global FUN_0817c640\n.set FUN_0817c640, _ZN11CNvAtapiQnxD0Ev");

int nvti_atapi_qnx_new(INvAtapi **out)
{
    if (!out)
        return 0x8000000e;
    *out = new (std::nothrow) CNvAtapiQnx;
    if (*out == 0)
        return 0x80000010;
    return 0;
}

CNvAtapiQnx::CNvAtapiQnx() : fd(-1), mem(0), mem_phys(0), x11c(0)
{
}

CNvAtapiQnx::~CNvAtapiQnx()
{
    Close();
}
