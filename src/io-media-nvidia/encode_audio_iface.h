#pragma interface
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];
extern const char nv_rc_expr[] __asm__("s_082acdfc");
extern const char nv_rc_fmt[] __asm__("s_082ace20");
extern const char nv_rc_file[] __asm__("s_082ace40");

#define NV_ASSERT(c, s, l) ((c) || (fprintf(_Stderr, nv_rc_fmt, nv_rc_file, l, s) && --*(volatile int *)0))

struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    unsigned m_ulRefCount;
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
    int AddRef();
    int Release();
};

struct CBuffers {
    virtual ~CBuffers();
    char pad[0x50];
};

struct CBuffersFixed : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void b0();
    };
    virtual void FixedKey();
};

struct CNvEvent {
    ~CNvEvent();
    int d[2];
};
