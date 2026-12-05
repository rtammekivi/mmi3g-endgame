/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN10CNvCdDriveC2Ei=d_0837ab71,_ZN10CNvCdDriveC1Ei=d_0837ab79 */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 getenv=0x08045198 atoi=0x08045ca8 devctl=0x08045690 _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char rc_expr[] __asm__("s_082a61cc");
extern const char rc_fmt[] __asm__("s_082a61f0");
extern const char rc_file[] __asm__("s_082a6210");
extern "C" int fprintf(void *f, const char *fmt, ...);
extern "C" char *getenv(const char *name);
extern "C" int atoi(const char *s);
extern "C" int devctl(int fd, int dcmd, void *data, int nbytes, int *info);
extern "C" int atexit(void (*f)(void));
extern char _Stderr[];

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, rc_fmt, rc_file, l, s) && --*(volatile int *)0))

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");
void nv_trace_tcf(void) __asm__("FUN_080ac220");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

static inline nv_trace *nv_trace_get(void)
{
    if (nv_trace_guard == 0) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_drive_env[] __asm__("s_082a62dc");
extern const char s_drive_fmt[] __asm__("s_082a62f0");
extern const char s_media_env[] __asm__("s_082a6310");
extern const char s_media_fmt[] __asm__("s_082a6328");
extern const char s_media_def_fmt[] __asm__("s_082a6348");
extern const char s_drive_def_fmt[] __asm__("s_082a6370");

struct NvCss;
NvCss *nv_css_get(void) __asm__("FUN_080c6f60");
void *cd_dev_get(void) __asm__("FUN_080abf20");
int cd_dev_x8(void *d) throw() __asm__("FUN_080ac0c0");
int cd_dev_xc(void *d) throw() __asm__("FUN_080ac0e0");

struct CNvDriveReadErrNotify {
    static CNvDriveReadErrNotify *GetInstance() throw();
};

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned m_ulRefCount;
    INvRefCountImpl() : m_ulRefCount(1) {}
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

struct CdDriveState {
    int x0;
    int x4;
    int x8;
    int xc;
    int x10;
    int x14;
    int x18;
    int drive_timeout;
    CNvDriveReadErrNotify *notify;
    NvCss *css;
    int x28;
    int x2c;
    int x30;
    int x34;
    int x38;
    int media_timeout;
};

struct CNvCdDrive : ICdDrive, INvRefCountImpl {
    int m_fd;
    int x10;
    int x14;
    int x18;
    int x1c;
    char *m_buf;
    int x24;
    int x28;
    int x2c;
    int x30;
    int x34;
    int x38;
    int x3c[16];
    CdDriveState m_st;
    CNvCdDrive(int fd);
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

__asm__(".set _ZN21CNvDriveReadErrNotify11GetInstanceEv, FUN_080ac180");
__asm__(".set _ZTV11INvRefCount, 0x082a689c - 8");
__asm__(".set _ZTV8ICdDrive, 0x082a6864 - 8");
__asm__(".set _ZTV10CNvCdDrive, 0x082a612c");
__asm__(".set _ZTT10CNvCdDrive, 0x082a6190");
__asm__(".global FUN_080a9580\n.set FUN_080a9580, _ZN10CNvCdDriveC2Ei\n"
        ".global FUN_080a9a00\n.set FUN_080a9a00, _ZN10CNvCdDriveC1Ei");

CNvCdDrive::CNvCdDrive(int fd)
    : m_fd(fd), x10(1), x14(0), x18(0), x1c(0), m_buf(0), x24(0), x28(-1), x2c(1), x30(0), x34(0), x38(0)
{
    char info[96];

    m_st.x8 = 0;
    m_st.drive_timeout = 0;
    m_st.css = nv_css_get();
    m_st.x38 = 0;
    devctl(m_fd, 0x40600c00, info, sizeof(info), 0);
    x14 = 0x930;
    m_buf = new char[0x24c0c];
    void *d = cd_dev_get();
    m_st.notify = CNvDriveReadErrNotify::GetInstance();
    m_st.x8 = cd_dev_x8(d);
    m_st.xc = cd_dev_xc(d);
    m_st.x10 = 32;
    m_st.x14 = 0;
    m_st.x28 = 0;
    m_st.x2c = 0;
    m_st.x30 = 0;
    m_st.x34 = 0;

    const char *e = getenv(s_drive_env);
    if (e) {
        m_st.drive_timeout = atoi(e);
        nv_trace_print(nv_trace_get(), 3, s_drive_fmt, m_st.drive_timeout);
    } else {
        m_st.drive_timeout = 7;
        nv_trace_print(nv_trace_get(), 1, s_drive_def_fmt, m_st.drive_timeout);
    }
    e = getenv(s_media_env);
    if (e) {
        m_st.media_timeout = atoi(e);
        nv_trace_print(nv_trace_get(), 3, s_media_fmt, m_st.media_timeout);
    } else {
        m_st.media_timeout = 30;
        nv_trace_print(nv_trace_get(), 1, s_media_def_fmt, m_st.media_timeout);
    }
}
