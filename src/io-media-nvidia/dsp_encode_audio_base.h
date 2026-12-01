#pragma interface
extern "C" int fprintf(void *f, const char *fmt, ...);
extern char _Stderr[];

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

struct CEncodeAudioBase : INvRefCountImpl, CBuffersFixed::ICallback {
    CEncodeAudioBase();
    virtual void v0(), v1(), v2(), v3(), v4(), v5();
    void b0();
    char m_priv[0x14];
    CBuffersFixed m_buffers;
    CNvEvent m_event;
};

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");

struct INvDspEncoder {
    virtual int d0();
    virtual void Release();
    virtual int d2();
    virtual int Close();
    virtual int d4();
    virtual int Stop();
};

struct CDspEncodeAudioBase : CEncodeAudioBase {
    std::string m_name;
    std::string m_tag;
    int m_a;
    INvDspEncoder *m_b;
    INvProfiler *m_prof;
    int m_id;
    CDspEncodeAudioBase(const char *name, const char *tag);
    ~CDspEncodeAudioBase();
};
