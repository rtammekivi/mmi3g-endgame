/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char s_cmedia[] __asm__("s_082adaa0");
extern const char s_cmdproc[] __asm__("s_082adaa8");
extern const char s_feeddata[] __asm__("s_082adab0");
extern const char s_ending[] __asm__("s_082adabc");
extern const char s_wait[] __asm__("s_082adac4");

struct CNvThread {
    CNvThread(const char *name, int prio, int x);
    virtual ~CNvThread();
    void Create(int x);
    void Stop();
    virtual void t0(), t1(), t2(), t3(), t4(), t5(), t6(), t7(), t8(), t9(), t10(), t11();
    char pad[60];
};

struct INvAvSync {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void c0(), c1();
    };
};

struct INvmBuffer;

template <class T, unsigned N> struct CNvQueue {
    struct ICallback {
        virtual ~ICallback() {}
        virtual void q0(), q1();
    };
};

struct CMediaCmdQueue {
    CMediaCmdQueue(int n);
    ~CMediaCmdQueue();
    char pad[48];
};

struct CMediaBufQueue {
    CMediaBufQueue(CNvQueue<INvmBuffer *, 1>::ICallback *cb, int n);
    ~CMediaBufQueue();
    char pad[48];
};

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct CMedia : CNvThread, INvAvSync::ICallback, CNvQueue<INvmBuffer *, 1>::ICallback {
    CMedia(int n, const char *name, int prio);
    virtual ~CMedia();
    virtual void key(), m1(), m2(), m3(), m4(), m5(), m6(), m7(), m8(), m9(), m10(), m11(), m12(), m13(), m14(),
        m15(), m16(), m17(), m18(), m19(), m20();
    CMediaCmdQueue m_cmds;
    CMediaBufQueue m_bufs;
    int m_a;
    int m_b;
    int m_c;
    int m_d;
    INvProfiler *m_prof;
    int m_id;
};

__asm__(".set _ZTVN9INvAvSync9ICallbackE, 0x082a6a9c - 8");
__asm__(".set _ZTVN8CNvQueueIP10INvmBufferLj1EE9ICallbackE, 0x082adb14 - 8");
__asm__(".set _ZTV6CMedia, 0x082ad9e4 - 8");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN9CNvThread6CreateEi, FUN_08167fa0");
__asm__(".set _ZN9CNvThread4StopEv, FUN_081680e0");
__asm__(".set _ZN14CMediaCmdQueueC1Ei, FUN_080e1d00");
__asm__(".set _ZN14CMediaCmdQueueD1Ev, FUN_080e1e60");
__asm__(".set _ZN14CMediaBufQueueC1EPN8CNvQueueIP10INvmBufferLj1EE9ICallbackEi, FUN_080e1fa0");
__asm__(".set _ZN14CMediaBufQueueD1Ev, FUN_080e2100");
__asm__(".global FUN_080e0740\n.set FUN_080e0740, _ZN6CMediaC2EiPKci");
__asm__(".global FUN_080e09e0\n.set FUN_080e09e0, _ZN6CMediaC1EiPKci");
__asm__(".global FUN_080e0c80\n.set FUN_080e0c80, _ZN6CMediaD2Ev");
__asm__(".global FUN_080e0e00\n.set FUN_080e0e00, _ZN6CMediaD1Ev");
__asm__(".global FUN_080e0f80\n.set FUN_080e0f80, _ZN6CMediaD0Ev");

CMedia::CMedia(int n, const char *name, int prio)
    : CNvThread(name, prio, 0), m_cmds(8), m_bufs(this, n), m_a(0), m_b(0), m_c(0), m_prof(nv_profiler()), m_id(-1)
{
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(s_cmedia, &m_id))) {
            m_prof->SetCount(m_id, 4);
            m_prof->SetName(m_id, 0, s_cmdproc);
            m_prof->SetName(m_id, 1, s_feeddata);
            m_prof->SetName(m_id, 2, s_ending);
            m_prof->SetName(m_id, 3, s_wait);
            m_prof->Enable(m_id, 3);
        }
    }
    CNvThread::Create(0);
}

CMedia::~CMedia()
{
    CNvThread::Stop();
    if (m_prof && m_id != -1) {
        m_prof->Destroy(m_id);
        m_id = -1;
    }
}
