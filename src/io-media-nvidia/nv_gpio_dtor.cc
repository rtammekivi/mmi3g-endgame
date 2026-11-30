/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082bc780");
extern const char nv_rc_fmt[] __asm__("s_082bc7a4");
extern const char nv_rc_file[] __asm__("s_082bc7c4");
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

struct INvGPIO : INvRefCount {
    virtual int i4() = 0;
    virtual int i5() = 0;
};

struct nv_rm_free_msg {
    int client;
    int parent;
    int handle;
    nv_rm_free_msg() { *(long long *)this = 0; }
};

int nv_rm_free(int op, nv_rm_free_msg *m) __asm__("FUN_0815b060");

struct CNvGPIO : INvGPIO, INvRefCountImpl {
    unsigned long AddRef();
    unsigned long Release();
    ~CNvGPIO();
    int i4();
    int i5();
    char pad[0x48 - 12];
    int client;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV7CNvGPIO, 0x082bc668");
__asm__(".set _ZTT7CNvGPIO, 0x082bc6b4");
__asm__(".global FUN_082282e0\n.set FUN_082282e0, _ZN7CNvGPIOD2Ev");
__asm__(".global FUN_082284c0\n.set FUN_082284c0, _ZN7CNvGPIOD1Ev");
__asm__(".global FUN_08228680\n.set FUN_08228680, _ZN7CNvGPIOD0Ev");

CNvGPIO::~CNvGPIO()
{
    nv_rm_free_msg m;
    m.client = client;
    m.parent = 0x10000000;
    m.handle = client;
    nv_rm_free(1, &m);
}
