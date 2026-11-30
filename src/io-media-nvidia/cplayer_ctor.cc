/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce= -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__("_ZTV7CPlayer = 0x0829bbd8");
__asm__(".global FUN_08053f0c\n.set FUN_08053f0c, _ZN7CPlayerD1Ev");
__asm__(".global FUN_08054150\n.set FUN_08054150, _ZN7CPlayerD0Ev");
__asm__(".set _ZN13INvmFileAudio9ICallbackC2Ev, FUN_080632bc");
__asm__(".set _ZN13INvmFileVideo9ICallbackC2Ev, FUN_0806333c");
__asm__(".set _ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackC2Ev, FUN_080632fc");
__asm__(".set _ZN8INvmCdda9ICallbackC2Ev, FUN_0806302c");
__asm__(".set _ZN13INvmFileAudio9ICallbackD2Ev, FUN_080632d0");
__asm__(".set _ZN13INvmFileVideo9ICallbackD2Ev, FUN_08063350");
__asm__(".set _ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackD2Ev, FUN_08063310");
__asm__(".set _ZN8INvmCdda9ICallbackD2Ev, FUN_08063290");
__asm__(".set _ZN11CPlayerListC1Ev, FUN_08063040");
__asm__(".set _ZN11CPlayerListD1Ev, FUN_080631bc");
__asm__(".set _ZN7NvQuad4C1Ev, FUN_08063008");
__asm__(".set _ZN21CNvDriveReadErrNotify11GetInstanceEv, FUN_080ac180");
__asm__(".set _ZN21CNvDriveReadErrNotify8RegisterEPNS_29INvDriveReadErrNotifyCallbackE, FUN_080ac1e0");
__asm__(".set _ZN21CNvDriveReadErrNotify10UnregisterEv, FUN_080ac200");

struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

#define TRACE0(lvl, fmt) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
    else \
        DBG->verbose = DBG->verbose

extern "C" {
namespace std {
long time(long *t);
char *ctime(const long *t);
int printf(const char *fmt, ...);
}
int pthread_self(void);
}
using std::time;
using std::ctime;
using std::printf;

extern const char fmt_s[] __asm__("s_0829819c");
extern const char msg_demuxer[] __asm__("s_08298bf0");
extern const char msg_audio_dec[] __asm__("s_08298c10");
extern const char msg_video_dec[] __asm__("s_08298c2c");
extern const char msg_no_err_notify[] __asm__("s_08298c48");
extern const char msg_ctor_done[] __asm__("s_08298c84");
extern const char str_succeeded[] __asm__("s_08298cac");
extern const char str_failed[] __asm__("s_08298cb8");

struct NvFactoryEntry;
#define NV_DEMUX_FACTORIES ((NvFactoryEntry *)0x082c4380)
#define NV_ADEC_FACTORIES ((NvFactoryEntry *)0x082c4448)
#define NV_VDEC_FACTORIES ((NvFactoryEntry *)0x082c4498)

int nv_failed(int r) __asm__("FUN_0804f7ec");
int nv_demux_register(NvFactoryEntry *e, unsigned n) __asm__("FUN_081135c0");
int nv_adec_register(NvFactoryEntry *e, unsigned n) __asm__("FUN_08113700");
int nv_vdec_register(NvFactoryEntry *e, unsigned n) __asm__("FUN_0810e0a0");

struct INvmFileAudio {
    struct ICallback {
        ICallback() throw();
        virtual ~ICallback();
        virtual void f(int, int);
        virtual void g(int);
        virtual void h();
        virtual void i();
        virtual void j();
    };
};

struct INvmFileVideo {
    struct ICallback {
        ICallback() throw();
        virtual ~ICallback();
        virtual void f(int, int);
        virtual void g(int);
        virtual void h();
        virtual void i();
        virtual void j();
    };
};

struct CNvDriveReadErrNotify {
    struct INvDriveReadErrNotifyCallback {
        INvDriveReadErrNotifyCallback() throw();
        virtual void n() = 0;
        virtual ~INvDriveReadErrNotifyCallback();
    };
    static CNvDriveReadErrNotify *GetInstance();
    void Register(INvDriveReadErrNotifyCallback *cb);
    void Unregister();
};

struct INvmCdda {
    struct ICallback {
        ICallback() throw();
        virtual ~ICallback();
    };
};

struct CPlayerList {
    CPlayerList();
    ~CPlayerList();
    char d[68];
};

struct NvQuad4 {
    NvQuad4() throw();
    int d[4];
};

struct CPlayer : INvmFileAudio::ICallback, INvmFileVideo::ICallback,
                 CNvDriveReadErrNotify::INvDriveReadErrNotifyCallback, INvmCdda::ICallback {
    virtual void key();
    virtual void v1();
    virtual void v2();
    CPlayer(int ok);
    ~CPlayer();
    int m16;
    int m20;
    int m24;
    int m28;
    CPlayerList list;
    CNvDriveReadErrNotify *err;
    NvQuad4 q;
    int ok;
};

CPlayer::CPlayer(int ok_)
{
    int r;

    ok = ok_;
    TRACE(0, fmt_s, msg_demuxer);
    r = nv_demux_register(NV_DEMUX_FACTORIES, 25);
    if (nv_failed(r))
        ok = 0;
    TRACE(0, fmt_s, msg_audio_dec);
    r = nv_adec_register(NV_ADEC_FACTORIES, 10);
    if (nv_failed(r))
        ok = 0;
    TRACE(0, fmt_s, msg_video_dec);
    r = nv_vdec_register(NV_VDEC_FACTORIES, 35);
    if (nv_failed(r))
        ok = 0;
    m20 = 0;
    m24 = 0;
    m28 = 0;
    m16 = 0;
    err = CNvDriveReadErrNotify::GetInstance();
    if (err)
        err->Register(this);
    else
        TRACE0(0, msg_no_err_notify);
    TRACE(0, msg_ctor_done, ok ? str_succeeded : str_failed);
}

CPlayer::~CPlayer()
{
    if (err)
        err->Unregister();
}
