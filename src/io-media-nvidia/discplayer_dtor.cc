/* asmtree-cflags: -O0 -fomit-frame-pointer -linkonce= */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__("_ZTV11CDiscPlayer = 0x082a0200");
__asm__(".set _ZN6DpNavID2Ev, FUN_08077898");
__asm__(".set _ZN7DpEventD2Ev, FUN_080778d8");
__asm__(".set _ZN21CNvDriveReadErrNotify29INvDriveReadErrNotifyCallbackD2Ev, FUN_08063310");
__asm__(".set _ZN21CNvDriveReadErrNotify10UnregisterEv, FUN_080ac200");
__asm__(".set _ZN5NvPtrD1Ev, FUN_0807775c");
__asm__(".global FUN_08068674\n.set FUN_08068674, _ZN11CDiscPlayerD2Ev");
__asm__(".global FUN_08068878\n.set FUN_08068878, _ZN11CDiscPlayerD1Ev");
__asm__(".global FUN_08068a7c\n.set FUN_08068a7c, _ZN11CDiscPlayerD0Ev");

struct DpNavI {
    virtual void key();
    virtual ~DpNavI();
};

struct DpEvent {
    virtual void key();
    virtual ~DpEvent();
};

struct CNvDriveReadErrNotify {
    struct INvDriveReadErrNotifyCallback {
        virtual ~INvDriveReadErrNotifyCallback();
        virtual void f();
    };
    void Unregister();
};

struct NvPtr {
    void *p;
    ~NvPtr();
};

struct IRel {
    virtual void AddRef();
    virtual void Release();
};

struct CDiscPlayer : DpNavI, DpEvent, CNvDriveReadErrNotify::INvDriveReadErrNotifyCallback {
    virtual void key();
    virtual ~CDiscPlayer();
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13(), v14(), v15(), v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28(), v29(), v30(), v31(), v32(), v33();
    NvPtr m_ptr;
    IRel *m_obj;
    CNvDriveReadErrNotify *m_notify;
};

CDiscPlayer::~CDiscPlayer()
{
    if (m_obj)
        m_obj->Release();
    if (m_notify)
        m_notify->Unregister();
}
