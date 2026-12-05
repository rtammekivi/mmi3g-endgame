/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=_ZN10NedlWorkerC2EPvS0_ii=d_0837a934,_ZN10NedlWorkerC1EPvS0_ii=d_0837a942 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");
__asm__(".set _ZN9NedlQueueC1Ej, FUN_080a2780");
__asm__(".set _ZN9NedlQueueD1Ev, FUN_080a2220");
__asm__(".set _ZTV15CNvWorkerThreadI9NedlQueueE, 0x082a5b90");
__asm__(".set _ZTV10NedlWorker, 0x082a4b2c");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _ZN10NedlWorker5StartEPv, FUN_080a01c0");
__asm__(".set _ZN10NedlWorker4StopEPv, FUN_080a02e0");
__asm__(".set _ZN10NedlWorker4NoopEPv, 0x080a03e0");
__asm__(".set _ZN10NedlWorker7SetRateEPv, 0x080a03c0");
__asm__(".global FUN_0809e9a0\n.set FUN_0809e9a0, _ZN10NedlWorkerC2EPvS0_ii");
__asm__(".global FUN_0809ed20\n.set FUN_0809ed20, _ZN10NedlWorkerC1EPvS0_ii");

extern const char s_thread_name[] __asm__("s_082a5968");
extern const char s_prof_name[] __asm__("s_082a597c");
extern const char s_wait_cmd[] __asm__("s_082a4e68");
extern const char s_blk_capture[] __asm__("s_082a598c");
extern const char s_blk_buffer[] __asm__("s_082a59a0");
extern const char s_blk_display[] __asm__("s_082a59b4");
extern const char s_start_capture[] __asm__("s_082a59c8");
extern const char s_stop_capture[] __asm__("s_082a59d8");

int NvThreadPriority(int p) throw();

struct INvProfiler {
    virtual int Create(const char *name, int *id);
    virtual int Destroy(int id);
    virtual int SetCount(int id, int n);
    virtual int SetName(int id, int i, const char *name);
    virtual int Enable(int id, int on);
};

INvProfiler *nv_profiler() __asm__("FUN_080bde80");
void *nv_display_get() __asm__("FUN_0816cae0");

static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct CNvThread {
    CNvThread(const char *name, int prio, int flags);
    virtual ~CNvThread();
    virtual void Create(int arg);
    virtual void t3(), t4(), t5(), t6(), t7(), t8(), t9(), t10();
    virtual int Run() = 0;
    char d[60];
};

struct CNvMutex {
    CNvMutex();
    ~CNvMutex();
    int d[2];
};

struct NedlQueue {
    NedlQueue(unsigned n);
    ~NedlQueue();
    int d[12];
};

template <class Q> struct CNvWorkerThread : CNvThread {
    CNvWorkerThread(const char *name, int prio, unsigned n) : CNvThread(name, prio, 1), queue(n) {}
    void Launch() { Create(0); }
    Q queue;
};

struct NedlWorker : CNvWorkerThread<NedlQueue> {
    typedef int (NedlWorker::*Handler)(void *c);
    NedlWorker(void *a, void *b, int c, int d);
    virtual ~NedlWorker();
    virtual int Run();
    int Start(void *c);
    int Stop(void *c);
    int Noop(void *c);
    int SetRate(void *c);
    void *x70;
    void *x74;
    void *x78;
    void *x7c;
    int x80[5];
    Handler handlers[4];
    float rate;
    void *xb8;
    int xbc;
    int xc0;
    char padc4[0xec - 0xc4];
    int xec;
    int xf0;
    CNvMutex m_mutex;
    CNvMutex m_lock;
    int x104;
    int x108;
    int x10c;
    int x110;
    INvProfiler *m_prof;
    int m_prof_id;
    int x11c;
    void *m_disp;
    int x124;
};

NedlWorker::NedlWorker(void *a, void *b, int c, int d)
    : CNvWorkerThread<NedlQueue>(s_thread_name, NvThreadPriority(36), 32), x70(a), x74(0), x78(0), x7c(0), rate(30.0f),
      xb8(b), xbc(c), xc0(d), xec(-1), xf0(0), x104(0), x108(0), x10c(0), x110(0), m_prof(nv_profiler()),
      m_prof_id(-1), x11c(0), m_disp(nv_display_get()), x124(0)
{
    if (m_prof) {
        if (NV_SUCCEEDED(m_prof->Create(s_prof_name, &m_prof_id))) {
            m_prof->SetCount(m_prof_id, 6);
            m_prof->SetName(m_prof_id, 0, s_wait_cmd);
            m_prof->SetName(m_prof_id, 1, s_blk_capture);
            m_prof->SetName(m_prof_id, 2, s_blk_buffer);
            m_prof->SetName(m_prof_id, 3, s_blk_display);
            m_prof->SetName(m_prof_id, 4, s_start_capture);
            m_prof->SetName(m_prof_id, 5, s_stop_capture);
            m_prof->Enable(m_prof_id, 0);
        }
    }
    for (unsigned i = 0; i < 5; i++)
        x80[i] = 0;
    handlers[0] = &NedlWorker::Start;
    handlers[1] = &NedlWorker::Stop;
    handlers[2] = &NedlWorker::Noop;
    handlers[3] = &NedlWorker::SetRate;
    Launch();
}
