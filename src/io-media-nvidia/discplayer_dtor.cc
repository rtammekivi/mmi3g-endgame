/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__("_ZTV11CDiscPlayer = 0x082a0200");
__asm__(".set _ZN6DpNavID2Ev, FUN_08077898");
__asm__(".set _ZN7DpEventD2Ev, FUN_080778d8");
__asm__(".set _ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackD2Ev, FUN_08063310");
__asm__(".set _ZN21CNvDriveReadErrNotify10UnregisterEv, FUN_080ac200");
__asm__(".set _ZN5NvPtrD1Ev, FUN_0807775c");
__asm__(".set _ZN6DpNavIC2Ev, FUN_08077884");
__asm__(".set _ZN7DpEventC2Ev, FUN_080778c4");
__asm__(".set _ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackC2Ev, FUN_080632fc");
__asm__(".set _ZN5NvPtrC1Ev, FUN_08077778");
__asm__(".set _ZN21CNvDriveReadErrNotify11GetInstanceEv, FUN_080ac180");
__asm__(".set _ZN21CNvDriveReadErrNotify8RegisterEPNS_29INvDriveReadErrNotifyCallbackE, FUN_080ac1e0");
__asm__(".global FUN_08068674\n.set FUN_08068674, _ZN11CDiscPlayerD2Ev");
__asm__(".global FUN_08068878\n.set FUN_08068878, _ZN11CDiscPlayerD1Ev");
__asm__(".global FUN_08068a7c\n.set FUN_08068a7c, _ZN11CDiscPlayerD0Ev");
__asm__(".global FUN_08068c80\n.set FUN_08068c80, _ZN11CDiscPlayerC2EP9iom_graph");
__asm__(".global FUN_080692a8\n.set FUN_080692a8, _ZN11CDiscPlayerC1EP9iom_graph");

struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE0(fmt) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
    else \
        DBG->verbose = DBG->verbose

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct iom_graph;

struct DpNavI {
    DpNavI() throw();
    virtual void key();
    virtual ~DpNavI();
};

struct DpEvent {
    DpEvent() throw();
    virtual void key();
    virtual ~DpEvent();
};

struct CNvDriveReadErrNotify {
    struct INvDriveReadErrNotifyCallback {
        INvDriveReadErrNotifyCallback() throw();
        virtual ~INvDriveReadErrNotifyCallback();
        virtual void f();
    };
    static CNvDriveReadErrNotify *GetInstance();
    void Register(INvDriveReadErrNotifyCallback *cb);
    void Unregister();
};

struct NvPtr {
    void *p;
    NvPtr();
    ~NvPtr();
};

struct IRel {
    virtual void Register(DpEvent *ev);
    virtual void Release();
};

struct CDiscPlayer : DpNavI, DpEvent, CNvDriveReadErrNotify::INvDriveReadErrNotifyCallback {
    virtual void key();
    CDiscPlayer(iom_graph *gr);
    virtual ~CDiscPlayer();
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13(), v14(), v15(), v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28(), v29(), v30(), v31(), v32(), v33();
    NvPtr m_ptr;
    IRel *m_obj;
    CNvDriveReadErrNotify *m_notify;
    int x18;
    void *m_ripper;
    char m_buf[0xb088];
    iom_graph *m_gr;
    int xb0ac;
};

extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_ctor_in[] __asm__("s_0829d570");
extern const char msg_audio_install[] __asm__("s_0829d588");
extern const char msg_video_install[] __asm__("s_0829d5d8");
extern const char msg_menu_failed[] __asm__("s_0829d628");
extern const char msg_drive_failed[] __asm__("s_0829d660");
extern const char msg_ctor_out[] __asm__("s_0829d69c");
extern const char msg_video_failed[] __asm__("s_0829d6b8");
extern const char msg_audio_failed[] __asm__("s_0829d6d8");
extern const char msg_ctor_failed[] __asm__("s_0829d6f8");
extern char audio_decoders[] __asm__("d_082c46ec");
extern char video_decoders[] __asm__("d_082c4714");

extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
void *memset(void *d, int c, unsigned n) throw();
}
using std::printf;
int nv_succeeded(int r) __asm__("FUN_0804f7d4");
int nvm_audio_decoders_install(void *d, int n) __asm__("FUN_08113700");
int nvm_video_decoders_install(void *d, int n) __asm__("FUN_0810e0a0");
IRel *dvd_menu_notifier_instance() __asm__("FUN_08096780");

CDiscPlayer::~CDiscPlayer()
{
    if (m_obj)
        m_obj->Release();
    if (m_notify)
        m_notify->Unregister();
}

CDiscPlayer::CDiscPlayer(iom_graph *gr)
{
    int er;

    TRACE(fmt_line, msg_ctor_in);
    m_gr = gr;
    TRACE(fmt_line, msg_audio_install);
    er = nvm_audio_decoders_install(audio_decoders, 5);
    if (nv_succeeded(er)) {
        TRACE(fmt_line, msg_video_install);
        er = nvm_video_decoders_install(video_decoders, 1);
        if (nv_succeeded(er)) {
            m_obj = dvd_menu_notifier_instance();
            if (m_obj)
                m_obj->Register(this);
            else
                TRACE0(msg_menu_failed);
            m_notify = CNvDriveReadErrNotify::GetInstance();
            if (m_notify)
                m_notify->Register(this);
            else
                TRACE0(msg_drive_failed);
            memset(m_buf, 0, sizeof m_buf);
            TRACE(fmt_line, msg_ctor_out);
            return;
        }
        TRACE(fmt_line, msg_video_failed);
    } else {
        TRACE(fmt_line, msg_audio_failed);
    }
    TRACE(fmt_line, msg_ctor_failed);
}
