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

struct CNvThread {
    virtual ~CNvThread();
    virtual void t0(), t1(), t2(), t3(), t4(), t5(), t6(), t7(), t8(), t9(), t10(), t11();
    char pad[60];
};

struct INvAvSync {
    struct ICallback {
        virtual ~ICallback();
        virtual void c0(), c1();
    };
};

struct INvmBuffer;

template <class T, unsigned N> struct CNvQueue {
    struct ICallback {
        virtual ~ICallback();
        virtual void q0(), q1();
    };
};

struct CMedia : CNvThread, INvAvSync::ICallback, CNvQueue<INvmBuffer *, 1>::ICallback {
    ~CMedia();
    virtual void m0(), m1(), m2(), m3(), m4(), m5(), m6(), m7(), m8(), m9(), m10(), m11(), m12(), m13(), m14(),
        m15(), m16(), m17(), m18(), m19(), m20();
    char pad[120];
};

struct INvAudio {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void a0(), a1(), a2();
    };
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

struct CMediaAudioBase : INvRefCountImpl, CMedia, INvAudio::ICallback, CBuffersFixed::ICallback {
    CMediaAudioBase();
    ~CMediaAudioBase() {}
    virtual void f0(), f1(), f2(), f3(), f4(), f5(), f6(), f7(), f8(), f9(), f10(), f11(), f12(), f13(), f14(),
        f15(), f16(), f17();
    char m_priv[0x66c];
    CBuffersFixed m_buffers;
    CNvEvent m_event;
    int m_798;
};

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");

struct INvDspDecoder {
    virtual int d0();
    virtual void Release();
    virtual int d2();
    virtual int Close();
    virtual int d4();
    virtual int Stop();
};

struct CDspMediaAudioBase : CMediaAudioBase {
    std::string m_name;
    std::string m_tag;
    int m_a;
    INvDspDecoder *m_b;
    INvProfiler *m_prof;
    int m_id;
    CDspMediaAudioBase(const char *name, const char *tag);
    ~CDspMediaAudioBase();
};
