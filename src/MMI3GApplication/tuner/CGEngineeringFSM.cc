/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 _ZTV16CGEngineeringFSM=0x09490c34 _ZN16CGEngineeringFSMC1EP19CEngineeringActions=0x0834dcbc _ZN25CEngineeringTimerListenerC2Ev=0x0808581c _ZN25CEngineeringEventListenerC2Ev=0x0834dc98 _ZN20CEngineeringFSMTimerC1EP25CEngineeringTimerListener=0x08094968 */
#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

extern const CHBTraceInfo traceTrigger __asm__("d_09cd8e70");
extern const CHBTraceInfo traceState __asm__("d_09cd8e7c");
extern const char fileNameEngineeringFSM[] __asm__("s_09490d08");
extern const char textTriggerCalled[] __asm__("s_09490e60");
extern const char textUserAbortAntennaDiagnostics[] __asm__("s_094910a0");
extern const char textIllegalCall[] __asm__("s_09490d84");
extern const char textClass[] __asm__("s_09490db8");
extern const char textNotProcessed[] __asm__("s_09490df4");
extern const char textTransition[] __asm__("s_09490dcc");
extern const char textExiting[] __asm__("s_09490d20");
extern const char textUndefinedState[] __asm__("s_09490d34");
extern const char textEngineeringOn[] __asm__("s_09490cac");
extern const char textAntennaDiagnosticsRunning[] __asm__("s_09490cdc");
extern const char *const engineeringStateNames[] __asm__("d_094914a8");

class CEngineeringFSMTimer {
public:
    CEngineeringFSMTimer(class CEngineeringTimerListener *listener);
    int isRunning() const { return m_running != 0; }
    void start(int delay, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[3];
    int m_running;
};

class CEngineeringTimerListener {
public:
    CEngineeringTimerListener();
    virtual ~CEngineeringTimerListener();
    virtual void processEvent(const int &event);

private:
    int m_4[3];
};

class CEngineeringEventListener {
public:
    CEngineeringEventListener();
    virtual ~CEngineeringEventListener();
    virtual void processFSMEvent(const int &event);
    void initialize() __asm__("FUN_0834da14");

private:
    int m_4[3];
};

class CEngineeringActions {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void reserved3();
    virtual void reserved4();
    virtual void reserved5();
    virtual void reserved6();
    virtual void reserved7();
    virtual void reserved8();
    virtual void reserved9();
    virtual void reserved10();
    virtual void reserved11();
    virtual void reserved12();
    virtual void reserved13();
    virtual void reserved14();
    virtual void reserved15();
    virtual void reserved16();
    virtual void reserved17();
    virtual void abortAntennaDiagnostics(const int &user, const bool &failed);
    virtual void reserved18();
    virtual void reserved19();
    virtual void reserved20();
    virtual void reserved21();
    virtual void reserved22();
    virtual void reserved23();
    virtual void reserved24();
    virtual void reserved25();
    virtual void reserved26();
    virtual void reserved27();
    virtual void reserved28();
    virtual void reserved29();
    virtual void reserved30();
    virtual void reserved31();
    virtual void reserved32();
    virtual void reserved33();
    virtual void reserved34();
    virtual void enableRequests(const int &enabled);
};

class CGEngineeringFSM : public CEngineeringTimerListener, public CEngineeringEventListener {
public:
    enum {
        GEngineering,
        Engineering,
        EngineeringOff,
        EngineeringIdle,
        EngineeringRequest,
        EngineeringOn,
        AntennaDiagnosticsIdle,
        AntennaDiagnosticsRunning,
        NoState
    };

    CGEngineeringFSM(CEngineeringActions *actions);
    virtual ~CGEngineeringFSM();
    virtual void processEvent(const int &event);
    virtual void processFSMEvent(const int &event);
    void setAntennaDelay(const int &delay) __asm__("FUN_0834da4c");
    void resetInitial(int state) __asm__("FUN_0834dabc");
    void userAbortAntennaDiagnostics() __asm__("FUN_0834f7dc");

private:
    int isInState(int state) const __asm__("FUN_0834da80");

    CEngineeringActions *m_actions;
    int m_initial[NoState + 1];
    int m_state;
    int m_busy;
    CEngineeringFSMTimer m_antennaTimer;
    int m_antennaDelay;
    int m_1;
    int m_enabled;
    int m_diagnosticsRunning;
};

CGEngineeringFSM::CGEngineeringFSM(CEngineeringActions *actions)
    : m_actions(actions), m_state(NoState), m_busy(0), m_antennaTimer(this), m_antennaDelay(1000), m_1(0),
      m_enabled(0), m_diagnosticsRunning(0)
{
    m_initial[GEngineering] = Engineering;
    m_initial[Engineering] = EngineeringOff;
    m_initial[EngineeringOff] = NoState;
    m_initial[EngineeringIdle] = EngineeringRequest;
    m_initial[EngineeringRequest] = NoState;
    m_initial[EngineeringOn] = AntennaDiagnosticsIdle;
    m_initial[AntennaDiagnosticsIdle] = NoState;
    m_initial[AntennaDiagnosticsRunning] = NoState;
    m_initial[NoState] = NoState;
    initialize();
}

void CGEngineeringFSM::setAntennaDelay(const int &delay)
{
    m_antennaDelay = delay;
    if (m_antennaTimer.isRunning())
        m_antennaTimer.start(m_antennaDelay, -1);
}

void CGEngineeringFSM::resetInitial(const int state)
{
    CHBTrace trace(&traceState);
    if (m_initial[state] != NoState)
        resetInitial(m_initial[state]);
    trace.info(textExiting, engineeringStateNames[state]);
    switch (state) {
    case GEngineering:
        m_initial[state] = Engineering;
        break;
    case Engineering:
        m_initial[state] = EngineeringOff;
        break;
    case EngineeringOff:
    case EngineeringIdle:
    case EngineeringRequest:
        break;
    case EngineeringOn:
        m_antennaTimer.stop();
        m_initial[state] = AntennaDiagnosticsIdle;
        break;
    case AntennaDiagnosticsIdle:
        break;
    case AntennaDiagnosticsRunning:
        m_actions->enableRequests(m_diagnosticsRunning ^ 1);
        break;
    case NoState:
        hbErrorMsg(2691, fileNameEngineeringFSM, textUndefinedState);
        break;
    }
}

void CGEngineeringFSM::userAbortAntennaDiagnostics()
{
    CHBTrace trace(&traceTrigger);
    trace.info(textTriggerCalled, textUserAbortAntennaDiagnostics);
    if (m_state == NoState) {
        hbAssertFailed(1307, fileNameEngineeringFSM);
    } else if (m_busy) {
        CHBFormatString message(textIllegalCall, textClass, textUserAbortAntennaDiagnostics);
        hbErrorMsg(1310, fileNameEngineeringFSM, message.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (isInState(AntennaDiagnosticsRunning)) {
                trace.info(textTransition, textAntennaDiagnosticsRunning, textAntennaDiagnosticsRunning, textEngineeringOn);
                m_actions->abortAntennaDiagnostics(1, false);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(textNotProcessed, engineeringStateNames[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
