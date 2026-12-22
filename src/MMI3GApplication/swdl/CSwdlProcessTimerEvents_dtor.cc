/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN23CSwdlProcessTimerEventsD0Ev=0x086ea974 _ZN23CSwdlProcessTimerEventsD1Ev=0x086eaa78 _ZTV23CSwdlProcessTimerEvents=0x095cec5c _ZN11CTimerEventD2Ev=0x09088b18 _ZN13CTimerHandlerD2Ev=0x080857fc _ZN11CWorkerListD1Ev=0x0861db94 _ZN12CProcessListD1Ev=0x0861dc2c */
#pragma interface

class CWorker {
public:
    virtual ~CWorker();
};

class CTimerEvent {
public:
    ~CTimerEvent();
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
    virtual void e8();
    virtual void e9();
};

class CTimerHandler {
public:
    ~CTimerHandler();
    virtual void timeout();
    int m_4[3];
};

class CWorkerList {
public:
    ~CWorkerList();
    CWorker *&operator[](int index) __asm__("FUN_0861e1fc");
    int size() const { return m_count; }
    int m_count;
    int m_4[6];
};

class CProcessList {
public:
    ~CProcessList();
    int m_0[4];
};

class CSwdlProcessTimerEvents : public CTimerEvent, public CTimerHandler {
public:
    virtual ~CSwdlProcessTimerEvents();
    void *m_owner;
    CWorker *m_first;
    CWorker *m_second;
    CWorker *m_third;
    CWorkerList m_workers;
    CWorker *m_timer;
    CProcessList m_processes;
};

CSwdlProcessTimerEvents::~CSwdlProcessTimerEvents()
{
    m_owner = 0;
    if (m_first) {
        delete m_first;
        m_first = 0;
    }
    if (m_second) {
        delete m_second;
        m_second = 0;
    }
    if (m_third) {
        delete m_third;
        m_third = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    for (int i = 0; i < m_workers.size(); i++) {
        if (m_workers[i]) {
            delete m_workers[i];
            m_workers[i] = 0;
        }
    }
}
