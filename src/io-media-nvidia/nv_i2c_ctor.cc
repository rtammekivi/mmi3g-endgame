/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#pragma interface
extern const char nv_rc_expr[] __asm__("s_082bc780");
extern const char nv_rc_fmt[] __asm__("s_082bc7a4");
extern const char nv_rc_file[] __asm__("s_082bc7c4");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_rc_fmt, nv_rc_file, l, s) && --*(volatile int *)0))

struct gt_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern gt_trace gt_trace_obj __asm__("d_083807ac");
extern char gt_trace_guard __asm__("d_0838079c");

void gt_trace_print(gt_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void gt_trace_tcf(void) __asm__("FUN_08228a40");

static inline gt_trace *gt_trace_get(void)
{
    if (gt_trace_guard == 0) {
        gt_trace *t = &gt_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        gt_trace_guard = 1;
        atexit(gt_trace_tcf);
    }
    return &gt_trace_obj;
}

extern const char gt_s_client[] __asm__("s_082bc7e4");
extern const char gt_s_device[] __asm__("s_082bc800");
extern const char gt_s_post[] __asm__("s_082bc81c");

int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
int nvrm_query_client(int id, int dev, int arg) __asm__("FUN_0815bc20");

struct INvRefCount {
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned long m_ulRefCount;
    INvRefCountImpl() : m_ulRefCount(1) {}
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
};

struct INvI2C : INvRefCount {
    virtual int i4() = 0;
    virtual int i5() = 0;
    virtual int i6() = 0;
    virtual int i7() = 0;
};

struct nv_rm_root_msg {
    int cls;
    int client;
    void zero() { __builtin_memset(this, 0, 8); }
};

struct nv_rm_dev_msg {
    int client;
    int parent;
    int cls;
    int x0c;
    unsigned long long params;
    void clear() { __builtin_memset(this, 0, sizeof(*this)); }
};

struct nv_rm_handle {
    int x0;
    int x4;
    int client;
};

struct CNvI2C : INvI2C, INvRefCountImpl {
    CNvI2C(int id, int *err);
    unsigned long AddRef();
    unsigned long Release();
    ~CNvI2C();
    int i4();
    int i5();
    int i6();
    int i7();
    int id;
    nv_rm_root_msg root;
    nv_rm_dev_msg dev;
    char pad[16];
    nv_rm_handle rm;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV6INvI2C, 0x082bc924");
__asm__(".set _ZTV6CNvI2C, 0x082bc6f0");
__asm__(".set _ZTT6CNvI2C, 0x082bc744");
__asm__(".global FUN_08226ea0\n.set FUN_08226ea0, _ZN6CNvI2CC2EiPi");
__asm__(".global FUN_082271c0\n.set FUN_082271c0, _ZN6CNvI2CC1EiPi");

CNvI2C::CNvI2C(int id, int *err) : id(id)
{
    rm.client = 0;
    *err = 0;
    root.zero();
    root.cls = 65;
    if (nvma_send(1, &root, sizeof(root))) {
        gt_trace_print(gt_trace_get(), 1, gt_s_client);
        *err = 0x8000000a;
    } else {
        dev.clear();
        rm.client = root.client;
        dev.client = root.client;
        dev.parent = 0x10000000;
        dev.cls = 0x80;
        int params = 0;
        dev.params = (unsigned int)&params;
        if (nvma_send(2, &dev, sizeof(dev))) {
            gt_trace_print(gt_trace_get(), 1, gt_s_device);
            *err = 0x8000000a;
        }
        if (nvrm_query_client(rm.client, 0x10000000, 1)) {
            gt_trace_print(gt_trace_get(), 1, gt_s_post);
            *err = 0x8000000a;
        }
    }
}
