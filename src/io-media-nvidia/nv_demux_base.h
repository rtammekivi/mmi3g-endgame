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
    INvRefCountImpl() : m_ulRefCount(1) {}
    ~INvRefCountImpl() { NV_ASSERT(m_ulRefCount == 0, nv_rc_expr, 134); }
    int AddRef();
    int Release();
};

struct CNvThread {
    CNvThread(const char *name, int prio, int x);
    virtual ~CNvThread();
    virtual void Create(int x);
    virtual void Stop();
    virtual void t0(), t1(), t2(), t3(), t4(), t5(), t6(), t7(), t8(), t9(), t10();
    char pad[0x3c];
};

struct CFrameQueue {
    CFrameQueue(int n);
    ~CFrameQueue();
    char pad[0x30];
};

int NvThreadPriority(int p) throw();

struct CBuffers {
    virtual ~CBuffers();
    char pad[0x50];
};

struct CBuffersFixed : CBuffers {
    struct ICallback {
        virtual ~ICallback() {}
        virtual int Notify() = 0;
    };
    CBuffersFixed(ICallback *cb, int size);
    virtual void FixedKey();
};

struct CDemuxBase : INvRefCountImpl, CNvThread {
    float m_speed;
    int m_state;
    CFrameQueue m_queue;
    CDemuxBase();
    virtual void d0();
    virtual ~CDemuxBase();
    virtual void d1(), d2(), d3(), d4(), d5(), d6(), d7(), d8(), d9(), d10(), d11(), d12();
    virtual int d13();
    virtual void d14(), d15(), d16(), d17();
};
