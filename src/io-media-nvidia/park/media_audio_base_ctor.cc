/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082ad920");
extern const char nv_rc_fmt[] __asm__("s_082ad944");
extern const char nv_rc_file[] __asm__("s_082ad964");
extern const char media_audio_name[] __asm__("s_082ad984");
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
    CMedia(int stack, const char *name, int prio);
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
    CBuffersFixed(ICallback *cb, int n);
    virtual void FixedKey();
};

struct CNvEvent {
    CNvEvent(int a, int b);
    ~CNvEvent();
    int d[2];
};

struct CMediaAudioConf {
    CMediaAudioConf();
    char pad[0x5c];
};

struct NvAudioMode {
    int a, b, c, d;
    NvAudioMode() : a(0), b(0), c(0), d(0) {}
};

struct NvAudioEnt {
    int cur;
    int def;
    int x8;
};

struct fk_static_obj;
fk_static_obj *fk_static_get(void) __asm__("FUN_0817a1c0");
int NvThreadPriority(int p) throw();

struct CMediaAudioBase;
int nv_adec_get_info_th(CMediaAudioBase *a, void *b) __asm__("FUN_080dfbe0");
int nv_adec_put_data_th(CMediaAudioBase *a, void *b) __asm__("FUN_080dfc00");

struct CMediaAudioBase : INvRefCountImpl, CMedia, INvAudio::ICallback, CBuffersFixed::ICallback {
    CMediaAudioBase();
    ~CMediaAudioBase() {}
    virtual void f0(), f1(), f2(), f3(), f4(), f5(), f6(), f7(), f8(), f9(), f10(), f11(), f12(), f13(), f14(),
        f15(), f16(), f17();
    int m_d0[3];
    fk_static_obj *m_static;
    CMediaAudioConf m_conf;
    int m_info[8];
    NvAudioMode m_mode;
    int (*m_get_info)(CMediaAudioBase *a, void *b);
    int (*m_put_data)(CMediaAudioBase *a, void *b);
    NvAudioEnt m_ent[114];
    char m_6cc[0x70];
    CBuffersFixed m_buffers;
    CNvEvent m_event;
    int m_798;
};

__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTVN8INvAudio9ICallbackE, 0x082ab9e4 - 8");
__asm__(".set _ZTVN13CBuffersFixed9ICallbackE, 0x082ab9d0 - 8");
__asm__(".set _ZTV13CBuffersFixed, 0x082b0b10 - 8");
__asm__(".set _ZTV15CMediaAudioBase, 0x082ad784");
__asm__(".set _ZTT15CMediaAudioBase, 0x082ad8e8");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _ZN6CMediaC2EiPKci, FUN_080e0740");
__asm__(".set _ZN6CMediaD2Ev, FUN_080e0c80");
__asm__(".set _ZN15CMediaAudioConfC1Ev, FUN_080e0280");
__asm__(".set _ZN8CBuffersD2Ev, FUN_08105f40");
__asm__(".set _ZN13CBuffersFixedC1EPNS_9ICallbackEi, FUN_08106b40");
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".global FUN_080ded40\n.set FUN_080ded40, _ZN15CMediaAudioBaseC2Ev");
__asm__(".global FUN_080df160\n.set FUN_080df160, _ZN15CMediaAudioBaseC1Ev");

CMediaAudioBase::CMediaAudioBase()
    : CMedia(64, media_audio_name, NvThreadPriority(2)), m_static(fk_static_get()),
      m_buffers(this, 4), m_event(0, 0)
{
    m_get_info = nv_adec_get_info_th;
    m_put_data = nv_adec_put_data_th;
    for (unsigned i = 0; i < 114; i++) {
        m_ent[i].cur = 0;
        m_ent[i].def = 0;
        m_ent[i].x8 = 0;
    }
    m_ent[5].def = 0;
    m_ent[6].def = 0;
    m_ent[15].def = 6;
    m_ent[16].def = 1;
    m_ent[14].def = 0;
    m_ent[17].def = 6;
    m_ent[18].def = 6;
    m_ent[19].def = 6;
    m_ent[24].def = 0;
    m_ent[30].def = 1;
    m_ent[21].def = 0;
    m_ent[20].def = 2;
    m_ent[23].def = 10000;
    m_ent[25].def = 3;
    m_ent[22].def = 0;
    m_ent[26].def = 0;
    m_ent[37].def = 2;
    m_ent[92].def = 4;
    m_ent[93].def = 3;
    m_ent[94].def = 3;
    m_ent[46].def = 1000;
    m_ent[47].def = 1000;
    m_ent[48].def = 1000;
    m_ent[50].def = 1000;
    m_ent[49].def = 0;
    m_ent[51].def = 500;
    m_ent[69].def = 0;
    m_ent[70].def = 1;
    m_ent[71].def = 2;
    m_ent[72].def = 2;
    m_ent[74].def = 20;
    m_ent[73].def = 0;
    m_ent[75].def = 80;
    m_ent[77].def = 1;
    m_ent[91].def = 1;
    m_ent[78].def = 100;
    m_ent[79].def = 250;
    m_ent[80].def = 460;
    m_ent[81].def = 0;
    m_ent[82].def = 0;
    m_ent[83].def = 0;
    m_ent[2].def = 2;
    m_ent[34].def = 0;
    m_ent[40].def = 5;
    m_ent[57].def = 20;
    m_ent[58].def = 20;
    __asm__ volatile ("");__asm__ volatile ("");__asm__ volatile ("");__asm__ volatile ("");__asm__ volatile ("");
    m_ent[54].def = 0;
    m_ent[59].def = 20;
    m_ent[60].def = 20;
    m_ent[61].def = 20;
    m_ent[62].def = 20;
    m_ent[86].def = 0;
    m_ent[36].def = 2;
    for (unsigned i = 0; i < 114; i++)
        m_ent[i].cur = m_ent[i].def;
    m_ent[14].cur = 0;
    m_ent[15].cur = 6;
    m_ent[16].cur = 1;
    m_ent[18].cur = 6;
    m_ent[17].cur = 6;
    m_ent[19].cur = 6;
    m_ent[24].cur = 0;
}
