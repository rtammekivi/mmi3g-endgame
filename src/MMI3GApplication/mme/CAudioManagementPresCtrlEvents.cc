/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CSPHSoundStubT {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void updateMutePin(int on);
    char m_pad[0xf0 - 4];
    int m_mutePin;
};

struct CAMPinEvent {
    char m_pad[20];
    unsigned char m_pin;
};

extern const char msgMutePin[] __asm__("s_096302a8");

class CAMPresCtrlPin {
public:
    CSPHSoundStubT *soundStub() { return (CSPHSoundStubT *)((char *)this + 0xe0); }
    void onMutePin(const CAMPinEvent &ev) __asm__("FUN_087e48cc");
};

void CAMPresCtrlPin::onMutePin(const CAMPinEvent &ev)
{
    const unsigned char &pin = ev.m_pin;
    CSPHSoundStubT *stub = soundStub();
    if (pin != stub->m_mutePin) {
        CHBTrace trace((const CHBTraceInfo *)0x09cfb1bc);
        int on = pin != 0;
        trace.info(msgMutePin, on);
        stub->updateMutePin(on);
    }
}

struct CAMStubT {
    char m_pad[116];
    int m_sinkName;
    char m_pad2[0x138 - 120];
    int m_state;
};

class CPSoundSettingsHandlerT {
public:
    void setSinkName(const int *name) __asm__("FUN_087ef64c");
};

extern const char msgSinkName[] __asm__("s_096317e8");

class CAMPresCtrlSink {
public:
    void onSinkName() __asm__("FUN_087e84e8");
    void moveLenses() __asm__("FUN_087e842c");
    int lensesMoving() const { return lensesState() != 0; }
    const int &lensesState() const { return m_400; }
    const int &lensesEnabled() const { return m_404; }
    char m_pad[0x3b0];
    CAMStubT *m_stub;
    char m_pad3b4[0x400 - 0x3b4];
    int m_400;
    int m_404;
    char m_pad408[0x41c - 0x408];
    CPSoundSettingsHandlerT m_soundSettings;
};

void CAMPresCtrlSink::onSinkName()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaebc);
    CAMStubT *stub = m_stub;
    const int *name = &stub->m_sinkName;
    if (stub->m_state == 2) {
        trace.info(msgSinkName, *name);
        m_soundSettings.setSinkName(name);
        if (lensesEnabled() && !lensesMoving())
            moveLenses();
    }
}

class CAudioRouterT {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void setMuteActivity(const int &activity);
};

extern const char msgSetMuteActivity[] __asm__("s_096315f4");
extern const char msgMuteEntAnnLineIn[] __asm__("s_09631630");
extern const char msgMuteEntAnn[] __asm__("s_09631658");
extern const char msgMuteDefault[] __asm__("s_09631678");

class CAMPresCtrlMute {
public:
    CAudioRouterT *router() { return (CAudioRouterT *)((char *)this + 0x284); }
    void requestSetMuteActivity(const int &activity) __asm__("FUN_087e81a8");
    char m_pad[0x3c8];
    int m_muteActivity;
};

void CAMPresCtrlMute::requestSetMuteActivity(const int &activity)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaf40);
    trace.info(msgSetMuteActivity, activity);
    router()->setMuteActivity(activity);
    switch (activity) {
    case 2:
        trace.info(msgMuteEntAnnLineIn);
        m_muteActivity = 0x9f;
        break;
    case 1:
        trace.info(msgMuteEntAnn);
        m_muteActivity = 0xa0;
        break;
    default:
        trace.info(msgMuteDefault);
        m_muteActivity = 0xa1;
        break;
    }
}

struct CSoundStubL {
    char m_pad[0x124];
    int m_mmiState;
};
class CAMStubL {
public:
    void setMovingLenses(const int &state) __asm__("FUN_08395814");
    char m_pad[120];
    int m_lensesState;
    const int &lensesState() const { return m_lensesState; }
};
extern const char msgLensesState[] __asm__("s_09631798");
extern const char msgLensesOut[] __asm__("s_096317b8");
extern const char msgLensesIn[] __asm__("s_096317d0");
class CAMPresCtrlLens {
public:
    CSoundStubL *soundStub() { return (CSoundStubL *)((char *)this + 0xe0); }
    void moveLenses() __asm__("FUN_087e842c");
    char m_pad[0x3b0];
    CAMStubL *m_stub;
    char m_pad3b4[0x404 - 0x3b4];
    int m_lensesEnabled;
};

void CAMPresCtrlLens::moveLenses()
{
    switch (soundStub()->m_mmiState) {
    case 3:
    case 6: {
        CHBTrace trace((const CHBTraceInfo *)0x09cfaeb0);
        int lenses = m_stub->lensesState();
        trace.info(msgLensesState, lenses);
        if (m_lensesEnabled) {
            if (lenses != 2) {
                trace.info(msgLensesOut);
                m_stub->setMovingLenses(2);
            }
        } else if (lenses == 2) {
            trace.info(msgLensesIn);
            m_stub->setMovingLenses(1);
        }
        break;
    }
    }
}

class CSGAudioManagementProxyV {
public:
    void requestMuteTheftProtection(const int &a, const int &b) __asm__("FUN_08390ab4");
};

extern const char msgResponseVariant[] __asm__("s_09631d90");
extern const char msgRetryTheftProtection[] __asm__("s_096307fc");

class CAMPresCtrlVariant {
public:
    void responseVariant(signed char variant) __asm__("FUN_087e93f8");
    char m_pad[0xd8];
    int m_d8;
    char m_pad_dc[0x3ac - 0xdc];
    CSGAudioManagementProxyV *m_proxy;
    char m_pad3b0[0x580 - 0x3b0];
    signed char m_variant;
    unsigned char m_engFlags;
    char m_pad582[0x590 - 0x582];
    int m_theftProtection;
};

void CAMPresCtrlVariant::responseVariant(signed char variant)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfae98);
    if (trace.isEnabled(64))
        trace.debug(msgResponseVariant, variant);
    m_variant = variant;
    if (!m_d8)
        return;
    if (((m_engFlags >> 3) & 1) && m_theftProtection) {
        if (trace.isEnabled(64))
            trace.debug(msgRetryTheftProtection);
        m_proxy->requestMuteTheftProtection(81, 0);
    }
}

struct CConn { int m_id; };
const char *connectionName(const CConn &conn) __asm__("FUN_087e41e4");
const char *amSinkName(int sink) __asm__("FUN_083816d8");
const char *amSourceName(int src) __asm__("FUN_08381cb0");
int amFindConnection(const int &sink, const int &source, CConn &conn) __asm__("FUN_087f2570");
extern const char msgPauseAudioSource[] __asm__("s_09631c54");
extern const char msgStopMixerError[] __asm__("s_09631a20");
extern const char msgPauseUnknown[] __asm__("s_09631c94");
class CAMProviderP {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void pauseConnection(const CConn &conn);
};
class CAMPresCtrlPause {
public:
    CAMProviderP *provider() { return (CAMProviderP *)((char *)this + 108); }
    bool updateMixerControl(const CConn &conn, const signed char &mode, bool start) __asm__("FUN_087e86c4");
    void responsePauseAudioSource(const int &sink, const int &source) __asm__("FUN_087e906c");
};

void CAMPresCtrlPause::responsePauseAudioSource(const int &sink, const int &source)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb198);
    CConn conn;
    conn.m_id = 0;
    if (amFindConnection(sink, source, conn) && conn.m_id) {
        if (trace.isEnabled(64))
            trace.debug(msgPauseAudioSource, connectionName(conn));
        if (conn.m_id == 16 || conn.m_id == 17) {
            if (updateMixerControl(conn, 1, false)) {
            } else
                trace.info(msgStopMixerError);
        }
        provider()->pauseConnection(conn);
    } else
        trace.warning(msgPauseUnknown, amSinkName(sink), amSourceName(source));
}
struct CHBTimerT { char m_0[16]; };
int hbTimerEquals(void *a, CHBTimerT *b) __asm__("FUN_080949b0");
struct CAMTimerEvent { char m_pad[20]; void *m_timer; };
extern const char msgLensTimerA[] __asm__("s_096317fc");
extern const char msgLensTimerB[] __asm__("s_09631834");
extern const char msgLensTimerC[] __asm__("s_09631874");
class CAMPresCtrlLensTimer {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void startTimer(CHBTimerT &t);
    void onLensTimer(const CAMTimerEvent &ev) __asm__("FUN_087e85c0");
    void moveLenses() __asm__("FUN_087e842c");
    char m_pad[0x3b8 - 4];
    int m_timerA;
    char m_timerB[0x3d0 - 0x3bc];
    CHBTimerT m_timerC;
    CHBTimerT m_timerE;
    unsigned char m_stateA;
    unsigned char m_stateB;
    char m_pad2[2];
    CHBTimerT m_timerF;
};
void CAMPresCtrlLensTimer::onLensTimer(const CAMTimerEvent &ev)
{
    if (hbTimerEquals(ev.m_timer, &m_timerC)) {
        CHBTrace trace((const CHBTraceInfo *)0x09cfb1bc);
        trace.info(msgLensTimerA, m_stateA);
        startTimer(*(CHBTimerT *)&m_timerA);
    } else if (hbTimerEquals(ev.m_timer, &m_timerE)) {
        CHBTrace trace((const CHBTraceInfo *)0x09cfb1bc);
        trace.info(msgLensTimerB, m_stateB);
        startTimer(*(CHBTimerT *)&m_timerB);
    } else if (hbTimerEquals(ev.m_timer, &m_timerF)) {
        CHBTrace trace((const CHBTraceInfo *)0x09cfb1bc);
        trace.info(msgLensTimerC);
        moveLenses();
    }
}
