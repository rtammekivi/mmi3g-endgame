#pragma interface
struct INvRefCount {
    virtual int AddRef() = 0;
    virtual int Release() = 0;
    virtual ~INvRefCount() {}
};

struct INvRefCountImpl : virtual INvRefCount {
    int m_cRef;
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
    virtual void m0(), m1(), m2(), m3(), m4(), m5(), m6(), m7(), m8(), m9(), m10(), m11(), m12(), m13(), m14(),
        m15(), m16(), m17(), m18(), m19(), m20();
    char pad[120];
};

struct INvAudio {
    struct ICallback {
        virtual ~ICallback();
        virtual void a0(), a1(), a2();
    };
};

struct CBuffersFixed {
    struct ICallback {
        virtual ~ICallback();
        virtual void b0();
    };
};

struct CMediaAudioBase : INvRefCountImpl, CMedia, INvAudio::ICallback, CBuffersFixed::ICallback {
    virtual void f0(), f1(), m8(), f3(), f4(), f5(), f6(), m14(), f8(), f9(), f10(), f11(), f12(), f13(), f14(),
        f15(), f16(), f17();
};

struct CDspMediaAudioBase : CMediaAudioBase {
    CDspMediaAudioBase(const char *name, const char *tag);
    virtual ~CDspMediaAudioBase();
};
