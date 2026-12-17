/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct CConn { int m_id; };
const char *connectionName(const CConn &conn) __asm__("FUN_087e41e4");
const char *amSinkName(int sink) __asm__("FUN_083816d8");
const char *amSourceName(int src) __asm__("FUN_08381cb0");
int amFindConnection(const int &sink, const int &source, CConn &conn) __asm__("FUN_087f2570");

int connectionZone(const CConn *conn) __asm__("FUN_087f25f0");
void errorMemoryEntry(int a, int b, int c, unsigned char d, long long e, int g, int h) __asm__("FUN_09027a18");
void errorMemoryUpdate(int conn, unsigned char zone, int a, int b, int c) __asm__("FUN_09027a74");
void avrcpVolumeStop();

struct CAMSourcePair {
    int sink;
    int source;
    int m_8;
    int m_12;
};

int isClusterConnection(const int &sink, const int &source) __asm__("FUN_087f2698");

struct CAMTimerR {
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isActive() const { return m_12 != 0; }
    int m_0[3];
    int m_12;
};

class CPClusterConnectionR {
public:
    void stopClusterConnection(const int &sink, const int &source) __asm__("FUN_087ee7e0");
    void startClusterConnection(const int &sink, const int &source) __asm__("FUN_087ee528");
    void errorClusterConnection(const int &sink, const int &source, const int &err) __asm__("FUN_087eeab8");
};

class CAMConnTrackerR {
public:
    void connectionStopped(const CConn *conn) __asm__("FUN_087ef0a0");
    void connectionStarted(const CConn *conn) __asm__("FUN_087ef1a0");
};

class CMicHandlerR {
public:
    void startAudio(const CConn &conn) __asm__("FUN_087f1d68");
    void stopAudio(const CConn &conn) __asm__("FUN_087f21f4");
};

int displayValue(char *p) __asm__("FUN_0809d03c");

struct CLogDevEventR {
    char m_pad[20];
    int m_reason;
    unsigned short m_id;
    unsigned short id() const { return m_id; }
};

struct CLogDevR {
    char m_pad[4];
    unsigned char m_hi;
    char m_5;
    short m_6;
    char m_pad8[56];
    unsigned char m_lo;
    unsigned char hi() const { return m_hi; }
    unsigned char lo() const { return m_lo; }
    int isConnected() const { return m_6 != 0x7fff; }
    unsigned short id() const { return (m_hi << 8) | m_lo; }
};

char *ioStub(CLogDevR *p) __asm__("FUN_08754ea4");
char *carStub(CLogDevR *p) __asm__("FUN_091f39b2");
void attachListener(char *stub, void *listener) __asm__("FUN_08c6dc20");
int registerNotify(char *stub) __asm__("FUN_08c5d65c");

struct CAMDisplayR {
    CLogDevR *m_stub;
    unsigned char m_580;
    unsigned char m_flags;
    unsigned short m_timer1;
    unsigned short m_timer2;
    short m_586;
    int m_opening;
    int m_kinematics;
    int m_590;
};

struct CAMStubR {
    char m_pad[120];
    int m_mmiState;
};

class CAudioRouterR {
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
    virtual void setDTCStatus(const int &status);
    char m_pad[0x8c - 4];
    int m_dtcStatus;
};

int connectionLookup(const CConn &conn, const unsigned char &zone, const int &cluster, int &sink, int &source) __asm__("FUN_087f24c8");

struct CAMSinkSource {
    int sink;
    int source;
};

struct CAMSourceList {
    int m_count;
    int m_capacity;
    CAMSourcePair *m_data;
    CAMSourcePair m_default;
    const CAMSourcePair &operator[](int i) const __asm__("FUN_087ea0a8");
};

struct CAMDevCtrlProxy {
    void registerSource(const int &id, unsigned char fblock, unsigned char inst, unsigned char nr) __asm__("FUN_08390948");
    void requestMuteTheftProtection(const int &a, const int &b) __asm__("FUN_08390ab4");
    void requestRevertToFactorySettings(const int &sink, const int &source) __asm__("FUN_083911ac");
    char m_pad[100];
    int m_available;
    CAMSinkSource m_foreground;
    int m_112;
    CAMSinkSource m_audible;
    unsigned char m_zone;
    char m_pad7d[0xbc - 0x7d];
    CAMSourceList m_currentEnt;
    int m_audibleState;
    char m_paddc[0xf4 - 0xdc];
    int m_foregroundState;
    int m_currentEntState;
};

class CAMProviderR {
public:
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void setAvailable(int available);
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void stopConnection(const CConn &conn);
    virtual void p12();
    virtual void startAudio(const CConn &conn);
    virtual void errorConnection(const CConn &conn, const unsigned &error);
    virtual void setAudible(const CConn &conn);
    virtual void startConnection(const CConn &conn, const int &mode);
    virtual void startEntConnection(const CConn &conn, const int &mode);
};

class CAMSelfR {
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
    virtual void theftActive(const int &n);
    virtual void startFailed(const int &n);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void resetConnection(const int &id);
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void revertDone(const CConn &conn, const int &result);
};

class CAMSoundStubR {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void refreshState(const int &state);
    virtual void updateForeground(const CConn &conn);
    char m_pad[0x124 - 4];
    int m_state;
    const int &state() const { return m_state; }
};

extern const char msgForeground[] __asm__("s_096302b8");
extern const char msgForegroundNA[] __asm__("s_096302fc");
extern const char msgForegroundState[] __asm__("s_09630358");
extern const char msgAudible[] __asm__("s_096303c0");
extern const char msgAudibleNA[] __asm__("s_09630404");
extern const char msgStopMixerErrorR[] __asm__("s_09631a20");
extern const char msgStopAudioSource[] __asm__("s_09631b84");
extern const char msgChangedMutePin[] __asm__("s_09631b9c");
extern const char msgStopResponse[] __asm__("s_09631bbc");
extern const char msgStopNA[] __asm__("s_09631bfc");
extern const char msgStartAudio[] __asm__("s_09631cec");
extern const char msgStartMixerError[] __asm__("s_09631d28");
extern const char msgStartNA[] __asm__("s_09631d40");
extern const char msgDispClosed[] __asm__("s_09630460");
extern const char msgDispOpen[] __asm__("s_0963048c");
extern const char msgDispNotMoving[] __asm__("s_096304b8");
extern const char msgDispClosing[] __asm__("s_096304e8");
extern const char msgDispTimer2[] __asm__("s_09630518");
extern const char msgDispOpening[] __asm__("s_09630534");
extern const char msgDispTimer1[] __asm__("s_09630564");
extern const char msgDispUndefined[] __asm__("s_09630580");
extern const char msgMMIState[] __asm__("s_096306dc");
extern const char msgSetDTC[] __asm__("s_09630714");
extern const char msgNoChangeDTC[] __asm__("s_0963072c");
extern const char msgRevert[] __asm__("s_09631420");
extern const char msgRevertNA[] __asm__("s_096308f0");
extern const char msgCurrentEnt[] __asm__("s_09631f50");
extern const char msgCurrentEntNA[] __asm__("s_09631f94");
extern const char msgConnIO[] __asm__("s_096305a4");
extern const char msgConnRUAux[] __asm__("s_096305c8");
extern const char msgRegRUAux[] __asm__("s_096305e4");
extern const char msgConnCar[] __asm__("s_09630608");
extern const char msgDisconnIO[] __asm__("s_09630624");
extern const char msgTheftActive[] __asm__("s_0963064c");
extern const char msgTheftInactive[] __asm__("s_09630670");
extern const char msgDispKin[] __asm__("s_09630698");
extern const char msgUnknownReason[] __asm__("s_096306b8");
extern const char strEmptyAM[] __asm__("s_096307ac");
extern const char strNotAM[] __asm__("s_096307b0");
extern const char msgResponseAM[] __asm__("s_096307b4");
extern const char msgRetryTheftAM[] __asm__("s_096307fc");
extern const char msgErrAudioSrc[] __asm__("s_09631a8c");
extern const char msgErrRetryEnt[] __asm__("s_09631ad8");
extern const char msgErrMaxEnt[] __asm__("s_09631af0");
extern const char msgErrRetryPhone[] __asm__("s_09631b14");
extern const char msgErrMaxPhone[] __asm__("s_09631b38");
extern const char msgErrMutePin[] __asm__("s_09631b64");

static inline int isRetryError(int e) { return e == 1 || e == 3; }

class CAMPresCtrlResp {
public:
    CAMSelfR *self() { return (CAMSelfR *)this; }
    CAMProviderR *provider() { return (CAMProviderR *)((char *)this + 108); }
    CAMSoundStubR *soundStub() { return (CAMSoundStubR *)((char *)this + 0xe0); }
    void responseForegroundAudioSource() __asm__("FUN_087e4940");
    void responseCurrentEntAudioSource() __asm__("FUN_087ea0e0");
    void responseSetAudibleAudioSource(const int &sink, const int &source) __asm__("FUN_087e4a40");
    void onDisplayTurnMechStatus() __asm__("FUN_087e4ba8");
    void onLogDevEvent(const CLogDevEventR &ev) __asm__("FUN_087e4d28");
    void onMMIState() __asm__("FUN_087e4ff0");
    void responseAudioManagement() __asm__("FUN_087e530c");
    void requestRevertToFactorySettings(const CConn &conn) __asm__("FUN_087e7ad0");
    int getActiveCluster(const CConn &conn) __asm__("FUN_087e5250");
    CAudioRouterR *router() { return (CAudioRouterR *)((char *)this + 0x284); }
    void responseStartAudio(const int &sink, const int &source) __asm__("FUN_087e9168");
    void responseStopAudioSource(const int &sink, const int &source) __asm__("FUN_087e8e04");
    void responseErrorAudioSource(const int &sink, const int &source, const int &error) __asm__("FUN_087e8ae4");
    bool updateMixerControl(const CConn &conn, const signed char &mode, bool start) __asm__("FUN_087e86c4");
    char m_pad[0xd8];
    int m_d8;
    char m_paddc[0x39c - 0xdc];
    char m_logDevListener[0x3ac - 0x39c];
    CAMDevCtrlProxy *m_proxy;
    char m_pad3b0[0x3b4 - 0x3b0];
    CAMStubR *m_stub;
    CConn m_entConn;
    CConn m_phoneConn;
    CConn m_lastConn;
    char m_pad3c4[0x3cc - 0x3c4];
    int m_mutePinSink;
    CAMTimerR m_connTimer;
    CAMTimerR m_phoneTimer;
    unsigned char m_connRetries;
    unsigned char m_phoneRetries;
    char m_pad3f2[0x3f4 - 0x3f2];
    CAMTimerR m_displayTimer;
    int m_404;
    CPClusterConnectionR m_cluster;
    char m_pad409[0x460 - 0x409];
    CAMConnTrackerR m_tracker;
    char m_pad461[0x46c - 0x461];
    CMicHandlerR m_mic;
    char m_pad46d[0x570 - 0x46d];
    CLogDevR *m_ruAuxIn;
    int m_574;
    CLogDevR *m_ioController;
    CAMDisplayR m_display;
};

void CAMPresCtrlResp::responseForegroundAudioSource()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaeec);
    CAMDevCtrlProxy *proxy = m_proxy;
    const CAMSinkSource &fg = proxy->m_foreground;
    if (proxy->m_foregroundState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (amFindConnection(fg.sink, fg.source, conn) && conn.m_id) {
            if (trace.isEnabled(64))
                trace.debug(msgForeground, connectionName(conn));
            provider()->startConnection(conn, 1);
            soundStub()->updateForeground(conn);
        } else
            trace.warning(msgForegroundNA, amSinkName(fg.sink), amSourceName(fg.source));
    } else
        trace.warning(msgForegroundState, proxy->m_foregroundState);
}

void CAMPresCtrlResp::responseCurrentEntAudioSource()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaee0);
    CAMSourceList &list = m_proxy->m_currentEnt;
    if (m_proxy->m_currentEntState == 2) {
        for (unsigned char i = 0; i < list.m_count; i++) {
            if (!list[i].m_8) {
                CConn conn;
                conn.m_id = 0;
                if (amFindConnection(list[i].sink, list[i].source, conn) && conn.m_id) {
                    if (trace.isEnabled(64))
                        trace.debug(msgCurrentEnt, connectionName(conn));
                    if (m_entConn.m_id == 20 && conn.m_id != 20)
                        avrcpVolumeStop();
                    m_entConn = conn;
                    provider()->startEntConnection(m_entConn, 1);
                } else
                    trace.warning(msgCurrentEntNA, amSinkName(list[i].sink), amSourceName(list[i].source));
            }
        }
    }
}

void CAMPresCtrlResp::responseSetAudibleAudioSource(const int &sink, const int &source)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1a4);
    CConn conn;
    conn.m_id = 0;
    if (amFindConnection(sink, source, conn) && conn.m_id) {
        if (trace.isEnabled(64))
            trace.debug(msgAudible, connectionName(conn));
        provider()->setAudible(conn);
        errorMemoryEntry(14, 34, 0, conn.m_id, 0, 0, 0);
        CAMDevCtrlProxy *proxy = m_proxy;
        const CAMSinkSource &aud = proxy->m_audible;
        if (proxy->m_audibleState == 2 && aud.sink == sink && aud.source == source) {
            if (connectionZone(&conn) == 1)
                errorMemoryUpdate(conn.m_id, proxy->m_zone, 1, 0, 0);
            else if (connectionZone(&conn) == 0)
                errorMemoryEntry(17, 34, 0, conn.m_id, proxy->m_zone, 0, 0);
        }
    } else
        trace.warning(msgAudibleNA, amSinkName(sink), amSourceName(source));
}

void CAMPresCtrlResp::responseStopAudioSource(const int &sink, const int &source)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb18c);
    CConn conn;
    conn.m_id = 0;
    if (isClusterConnection(sink, source)) {
        m_cluster.stopClusterConnection(sink, source);
        return;
    }
    if (amFindConnection(sink, source, conn) && conn.m_id) {
        if (trace.isEnabled(64))
            trace.debug(msgStopAudioSource, connectionName(conn));
        switch (conn.m_id) {
        case 100:
        case 105:
        case 113:
            conn = m_lastConn;
            m_lastConn.m_id = 0;
            break;
        case 97:
        case 99:
        case 104:
            m_phoneRetries = 0;
            m_phoneTimer.stop();
            m_phoneConn.m_id = 0;
            break;
        case 16:
        case 17:
            if (updateMixerControl(conn, 1, false)) {
            } else
                trace.info(msgStopMixerErrorR);
            break;
        case 96:
            if (m_mutePinSink != sink) {
                if (trace.isEnabled(64))
                    trace.debug(msgChangedMutePin, amSinkName(sink), amSinkName(m_mutePinSink));
                return;
            }
            m_mutePinSink = -2;
            break;
        }
        m_tracker.connectionStopped(&conn);
        provider()->stopConnection(conn);
        if (conn.m_id == 20)
            avrcpVolumeStop();
        if (trace.isEnabled(64))
            trace.debug(msgStopResponse, connectionName(conn));
        int zone = connectionZone(&conn);
        switch (zone) {
        case 0:
            m_connRetries = zone;
            m_connTimer.stop();
            break;
        case 1:
            errorMemoryUpdate(conn.m_id, 0, 0, 0, 0);
            break;
        }
    } else
        trace.warning(msgStopNA, amSinkName(sink), amSourceName(source));
}

void CAMPresCtrlResp::responseStartAudio(const int &sink, const int &source)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1b0);
    CConn conn;
    conn.m_id = 0;
    if (isClusterConnection(sink, source)) {
        m_cluster.startClusterConnection(sink, source);
        return;
    }
    if (amFindConnection(sink, source, conn) && conn.m_id) {
        if (trace.isEnabled(64))
            trace.debug(msgStartAudio, connectionName(conn));
        m_tracker.connectionStarted(&conn);
        switch (conn.m_id) {
        case 100:
        case 105:
        case 113:
            conn = m_lastConn;
            break;
        case 16:
        case 17:
            if (updateMixerControl(conn, 1, true)) {
            } else {
                trace.info(msgStartMixerError);
                provider()->errorConnection(conn, 3);
                self()->startFailed(conn.m_id);
                return;
            }
            break;
        case 97:
        case 99:
        case 104:
            m_phoneRetries = 0;
            m_phoneTimer.stop();
            m_mic.startAudio(conn);
            return;
        case 86: case 87: case 88: case 89: case 90:
        case 98:
        case 103:
        case 112:
        case 114: case 115:
            m_mic.startAudio(conn);
            return;
        case 8:
            errorMemoryEntry(13, 34, 0, m_entConn.m_id, 0, 0, 0);
            break;
        }
        provider()->startAudio(conn);
        int zone = connectionZone(&conn);
        if (zone == 0) {
            m_connRetries = zone;
            m_connTimer.stop();
        }
    } else
        trace.warning(msgStartNA, amSinkName(sink), amSourceName(source));
}

void CAMPresCtrlResp::onDisplayTurnMechStatus()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaec8);
    switch (displayValue(carStub(m_display.m_stub) + 0x1a8)) {
    case 0:
        trace.info(msgDispClosed);
        break;
    case 1:
        trace.info(msgDispOpen);
        break;
    case 2:
        trace.info(msgDispNotMoving);
        break;
    case 3:
        trace.info(msgDispClosing);
        if (!m_404) {
            if (trace.isEnabled(64))
                trace.debug(msgDispTimer2, m_display.m_timer2);
            m_displayTimer.stop();
            m_displayTimer.start(m_display.m_timer2, 1);
        }
        break;
    case 4: {
        trace.info(msgDispOpening);
        CAMDisplayR &d = m_display;
        if (!d.m_opening && m_404) {
            if (trace.isEnabled(64))
                trace.debug(msgDispTimer1, m_display.m_timer1);
            m_displayTimer.stop();
            m_displayTimer.start(m_display.m_timer1, 1);
            d.m_opening = 1;
        }
        break;
    }
    default:
        trace.info(msgDispUndefined);
        break;
    }
}

static inline int isOpening(const int &s, int v) { return s == 4 || v == 1; }
void CAMPresCtrlResp::onMMIState()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaed4);
    const int &state = m_stub->m_mmiState;
    trace.info(msgMMIState, state);
    switch (state) {
    case 3:
    case 4:
    case 9:
    case 10: {
        m_404 = 1;
        CAMDisplayR &d = m_display;
        int v = displayValue(carStub(d.m_stub) + 0x1a8);
        if (!d.m_opening) {
            if (!d.m_kinematics || isOpening(state, v) || v == 4) {
                if (trace.isEnabled(64))
                    trace.debug(msgDispTimer1, m_display.m_timer1);
                m_displayTimer.stop();
                m_displayTimer.start(m_display.m_timer1, 1);
                m_display.m_opening = 1;
            }
        }
        int dtc = m_d8 == 1 ? 1 : 2;
        CAudioRouterR *r = router();
        const int *cur = &r->m_dtcStatus;
        if (dtc != *cur) {
            if (trace.isEnabled(64))
                trace.debug(msgSetDTC, dtc);
            r->setDTCStatus(dtc);
        } else {
            if (trace.isEnabled(64))
                trace.debug(msgNoChangeDTC, dtc);
        }
        break;
    }
    default: {
        m_404 = 0;
        CAMDisplayR &d = m_display;
        d.m_opening = 0;
        if (!d.m_kinematics) {
            if (trace.isEnabled(64))
                trace.debug(msgDispTimer2, m_display.m_timer2);
            m_displayTimer.stop();
            m_displayTimer.start(m_display.m_timer2, 1);
        } else {
            int v = displayValue(carStub(d.m_stub) + 0x1a8);
            int closed = v == 3 || v == 0;
            if (closed) {
                if (trace.isEnabled(64))
                    trace.debug(msgDispTimer2, m_display.m_timer2);
                m_displayTimer.stop();
                m_displayTimer.start(m_display.m_timer2, 1);
            }
        }
        break;
    }
    }
}

void CAMPresCtrlResp::requestRevertToFactorySettings(const CConn &conn)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaf4c);
    if (trace.isEnabled(64))
        trace.debug(msgRevert, connectionName(conn));
    int sink = -2;
    int source = -2;
    int found = connectionLookup(conn, m_display.m_580, getActiveCluster(conn), sink, source);
    if (found && sink != -2) {
        if (conn.m_id == 1)
            sink = -1;
        m_proxy->requestRevertToFactorySettings(sink, source);
        self()->resetConnection(84);
        self()->resetConnection(83);
        self()->resetConnection(86);
        self()->resetConnection(87);
        self()->resetConnection(88);
        self()->resetConnection(89);
        self()->resetConnection(90);
        self()->resetConnection(92);
        self()->revertDone(m_entConn, 0);
    } else
        trace.warning(msgRevertNA);
}

void CAMPresCtrlResp::onLogDevEvent(const CLogDevEventR &ev)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb1bc);
    switch (ev.m_reason) {
    case 11:
        if (m_ioController->id() == ev.id()) {
            trace.info(msgConnIO);
            attachListener(ioStub(m_ioController), m_logDevListener);
            registerNotify(ioStub(m_ioController));
        } else if (m_ruAuxIn->id() == ev.id()) {
            trace.info(msgConnRUAux);
            if (m_d8) {
                trace.info(msgRegRUAux);
                m_proxy->registerSource(149, m_ruAuxIn->hi(), m_ruAuxIn->lo(), 1);
                m_proxy->registerSource(150, m_ruAuxIn->hi(), m_ruAuxIn->lo(), 2);
            }
        } else if (m_display.m_stub->id() == ev.id()) {
            trace.info(msgConnCar);
            attachListener(carStub(m_display.m_stub), m_logDevListener);
            registerNotify(carStub(m_display.m_stub));
        }
        break;
    case 12:
        if (m_ioController->id() == ev.id())
            trace.info(msgDisconnIO);
        break;
    case 1:
        if (m_ioController->id() == ev.id()) {
            if (displayValue(ioStub(m_ioController) + 0x1a8) == 1) {
                trace.info(msgTheftActive);
                m_display.m_flags |= 8;
                if (m_display.m_590)
                    self()->theftActive(6);
            } else {
                trace.info(msgTheftInactive);
                m_display.m_flags &= ~8;
                if (m_display.m_590)
                    self()->startFailed(6);
            }
        } else if (m_display.m_stub->id() == ev.id()) {
            if (!m_display.m_kinematics) {
                trace.info(msgDispKin);
                m_display.m_kinematics = 1;
            }
            onDisplayTurnMechStatus();
        }
        break;
    default:
        trace.info(msgUnknownReason, ev.m_reason);
        break;
    }
}

static inline int anyOne(int a, int b) { return a == 1 || b == 1; }

void CAMPresCtrlResp::responseAudioManagement()
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfaef8);
    const int &avail = m_proxy->m_available;
    trace.info(msgResponseAM, avail ? strEmptyAM : strNotAM);
    if (!(m_display.m_flags & 1) && avail)
        m_display.m_flags |= 1;
    provider()->setAvailable(avail);
    if (avail) {
        CAMSoundStubR *stub = soundStub();
        if (stub->state() != 8)
            stub->refreshState(stub->m_state);
        if (m_ruAuxIn->isConnected()) {
            trace.info(msgRegRUAux);
            m_proxy->registerSource(149, m_ruAuxIn->hi(), m_ruAuxIn->lo(), 1);
            m_proxy->registerSource(150, m_ruAuxIn->hi(), m_ruAuxIn->lo(), 2);
        }
        if (((m_display.m_flags >> 3) & 1) && m_display.m_590) {
            if (trace.isEnabled(64))
                trace.debug(msgRetryTheftAM);
            m_proxy->requestMuteTheftProtection(81, 0);
        }
    } else {
        m_connRetries = 0;
        m_phoneRetries = 0;
        m_connTimer.stop();
        m_phoneTimer.stop();
    }
    int dtc = avail == 1 ? 1 : 2;
    if (anyOne(m_404, dtc)) {
        CAudioRouterR *r = router();
        const int *cur = &r->m_dtcStatus;
        if (dtc != *cur) {
            if (trace.isEnabled(64))
                trace.debug(msgSetDTC, dtc);
            r->setDTCStatus(dtc);
        } else {
            if (trace.isEnabled(64))
                trace.debug(msgNoChangeDTC, dtc);
        }
    }
}

void CAMPresCtrlResp::responseErrorAudioSource(const int &sink, const int &source, const int &error)
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb180);
    CConn conn;
    conn.m_id = 0;
    if (isClusterConnection(sink, source)) {
        m_cluster.errorClusterConnection(sink, source, error);
        return;
    }
    if (amFindConnection(sink, source, conn) && conn.m_id) {
        if (trace.isEnabled(64))
            trace.debug(msgErrAudioSrc, connectionName(conn), error);
        int zone = connectionZone(&conn);
        if (zone == 0 && isRetryError(error)) {
            if (m_connRetries <= 99) {
                if (!m_connTimer.isActive()) {
                    m_connTimer.start(500, 1);
                    m_connRetries++;
                    trace.info(msgErrRetryEnt);
                }
                return;
            }
            trace.info(msgErrMaxEnt);
            m_connRetries = zone;
            m_connTimer.stop();
        }
        register int pc __asm__("r3") = m_phoneConn.m_id;
        if (pc == conn.m_id && isRetryError(error)) {
            if (m_phoneRetries <= 99) {
                if (!m_phoneTimer.isActive()) {
                    m_phoneTimer.start(500, 1);
                    m_phoneRetries++;
                    trace.info(msgErrRetryPhone);
                }
                return;
            }
            trace.info(msgErrMaxPhone);
            m_phoneRetries = 0;
            m_phoneTimer.stop();
            m_phoneConn.m_id = 0;
        }
        switch (conn.m_id) {
        case 100:
        case 105:
        case 113:
            conn = m_lastConn;
            m_lastConn.m_id = 0;
            break;
        case 86: case 87: case 88: case 89: case 90:
        case 98:
        case 103:
        case 112:
        case 114: case 115:
            m_mic.stopAudio(conn);
            break;
        case 16:
        case 17:
            if (updateMixerControl(conn, 1, false)) {
            } else
                trace.info(msgStopMixerErrorR);
            break;
        case 96:
            if (m_mutePinSink != sink) {
                if (trace.isEnabled(64))
                    trace.debug(msgErrMutePin, amSinkName(m_mutePinSink));
                return;
            }
            m_mutePinSink = -2;
            break;
        }
        m_tracker.connectionStopped(&conn);
        provider()->errorConnection(conn, (unsigned)error);
        if (connectionZone(&conn) == 1)
            errorMemoryUpdate(conn.m_id, 0, 0, 0, 0);
    }
}
