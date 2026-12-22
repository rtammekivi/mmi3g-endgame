/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN17CSwdlTimerProcessD0Ev=0x086eb5b8 _ZTV17CSwdlTimerProcess=0x095ced78 _ZN12CTimerThreadD2Ev=0x08c78280 _ZN11CFinishHookD2Ev=0x086edc5c _ZN11CFlashTimerD1Ev=0x08c7cdc0 _ZN8CKeyDataD1Ev=0x086de0a0 _ZN15CSwdlFlashEventD1Ev=0x086eb58c */
#pragma interface

class CTimerThread {
public:
    virtual ~CTimerThread();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    int m_4[10];
};

class CFinishHook {
public:
    virtual ~CFinishHook();
    int m_4[6];
};

class CFlashTimer {
public:
    ~CFlashTimer();
    int m_0[4];
};

class CKeyData {
public:
    ~CKeyData();
    int m_0[2];
};

class CSwdlFlashEvent {
public:
    ~CSwdlFlashEvent();
    int m_0[13];
};

class CSwdlTimerProcess : public CTimerThread, public CFinishHook {
public:
    virtual ~CSwdlTimerProcess();
    CFlashTimer m_timer;
    CKeyData m_key;
    CSwdlFlashEvent m_event;
    char *m_buffer;
};

CSwdlTimerProcess::~CSwdlTimerProcess()
{
    if (m_buffer) {
        delete[] m_buffer;
        m_buffer = 0;
    }
}
