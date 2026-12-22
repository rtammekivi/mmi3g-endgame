/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN20CSkipFSMEventHandlerC2Ev=0x0840121c _ZN20CMainFSMEventHandlerC2Ev=0x084033b4 _ZTV16CPlaybackSkipFSM=0x09505740 _ZTV16CPlaybackMainFSM=0x09505cfc _ZN16CPlaybackSkipFSMC1EP20CPlaybackSkipActions=0x08401240 _ZN16CPlaybackMainFSMC1EP20CPlaybackMainActions=0x084033d8 _ZN16CPlaybackDmsBaseC2Ev=0x08f95724 _ZTV12CPlaybackDms=0x09506670 _ZN17CPlaybackFileListC1Ev=0x083f97a4 _ZN12CPlaybackDmsC1EP19CPlaybackControllerPvi=0x08407408 _ZN19CGMmeZoneControllerC2EPvi=0x083ff854 _ZN20CPlaybackMainActionsC2Ev=0x08402fd8 _ZN20CPlaybackSkipActionsC2Ev=0x08400f14 _ZTV19CPlaybackController=0x09502fac _ZN17CPlaybackNotifierC1EP19CPlaybackControllerP16CPlaybackMainFSMPK9CHBString=0x083fc210 _ZN19CPlaybackControllerC1EP13CPlaybackZoneiPK9CHBString=0x083f655c memset=0x0804b7cc */
#pragma interface
#include "CHBString.h"

struct CGMmePlaybackEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer();

    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    int m_0[4];
};

class CSkipFSMEventHandler {
public:
    CSkipFSMEventHandler();
    virtual ~CSkipFSMEventHandler();
    virtual void processEvent(const CGMmePlaybackEvent &event);

    int m_4[3];
};

class CMainFSMEventHandler {
public:
    CMainFSMEventHandler();
    virtual ~CMainFSMEventHandler();
    virtual void processEvent(const CGMmePlaybackEvent &event);

    int m_4[3];
};

void traceSkipFSMQueue(CSkipFSMEventHandler *handler) __asm__("FUN_08400fb8");
void traceMainFSMQueue(CMainFSMEventHandler *handler) __asm__("FUN_08403080");

class CPlaybackMainActions {
public:
    CPlaybackMainActions();
    virtual ~CPlaybackMainActions();
    virtual void mainAction2();
    virtual void mainAction3();
    virtual void mainAction4();
    virtual void mainAction5();
    virtual void mainAction6();
    virtual void mainAction7();
    virtual void mainAction8();
    virtual void mainAction9();
    virtual void mainAction10();
    virtual void mainAction11();
    virtual void mainAction12();
    virtual void mainAction13();
    virtual void mainAction14();
    virtual void mainAction15();
    virtual void mainAction16();
    virtual void mainAction17();
    virtual void mainAction18();
    virtual void mainAction19();
    virtual void mainAction20();
    virtual void mainAction21();
    virtual void mainAction22();
    virtual void mainAction23();
    virtual void mainAction24();
    virtual void mainAction25();
    virtual void mainAction26();
    virtual void mainAction27();
    virtual void mainAction28();
    virtual void mainAction29();
    virtual void mainAction30();
    virtual void mainAction31();
    virtual void mainAction32();
    virtual void mainAction33();
    virtual void mainAction34();
    virtual void mainAction35();
    virtual void mainAction36();

    int m_4;
};

class CPlaybackSkipActions {
public:
    CPlaybackSkipActions();
    virtual ~CPlaybackSkipActions();
    virtual void skipAction2();
    virtual void skipAction3();
    virtual void skipAction4();
    virtual void skipAction5();
    virtual void skipAction6();
    virtual void skipAction7();
    virtual void skipAction8();
    virtual void skipAction9();

    int m_4;
};

class CPlaybackSkipFSM : public CHBTimerListener, public CSkipFSMEventHandler {
public:
    enum State {
        GMmePlaybackSkip,
        Idle,
        WaitIdle,
        Requested,
        RequestExecute,
        RequestDelayed,
        RequestNotPlayable,
        WaitRequested,
        Queue,
        Undefined
    };

    CPlaybackSkipFSM(CPlaybackSkipActions *actions);
    virtual ~CPlaybackSkipFSM();
    virtual void processEvent(const CGMmePlaybackEvent &event);
    void init() __asm__("FUN_08402cdc");
    void setTimeOut(const int &timeOut) __asm__("FUN_08400ff0");

    CPlaybackSkipActions *m_actions;
    int m_initial[Undefined + 1];
    int m_state;
    int m_busy;
    CHBTimer m_timer;
    int m_timeOut;
    unsigned long long m_68;
    unsigned long long m_70;
    int m_index;
    unsigned long long m_msid;
    CHBString m_path;
    int m_time;
    unsigned long long m_fid;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    int m_skipCounter;
};

class CPlaybackMainFSM : public CHBTimerListener, public CMainFSMEventHandler {
public:
    enum State {
        GMmePlaybackMain,
        Root,
        NotConnected,
        NotConnectedDefault,
        NormalOperation,
        Stop,
        StopEnter,
        StopRequested,
        StopConfirmed,
        Pause,
        PauseEnter,
        PauseRequested,
        PauseConfirmed,
        PauseRequestDelayed,
        PauseRequestObsolete,
        PauseUnexpectedStop,
        Play,
        PlayRequested,
        PlayConfirmed,
        PlayEnter,
        PlayOnHold,
        PlayExpectStop,
        PlayUnexpectedStop,
        PlayRequestObsolete,
        PlayRequestDelayed,
        FastSlow,
        FastSlowRequested,
        FastSlowConfirmed,
        FastSlowEnter,
        FastSlowOnHold,
        FastSlowExpectStop,
        FastSlowUnexpectedStop,
        FastSlowUnexpectedPlay,
        Error,
        Undefined
    };

    CPlaybackMainFSM(CPlaybackMainActions *actions);
    virtual ~CPlaybackMainFSM();
    virtual void processEvent(const CGMmePlaybackEvent &event);
    void init() __asm__("FUN_08406d24");

    CPlaybackMainActions *m_actions;
    int m_initial[Undefined + 1];
    int m_state;
    int m_busy;
    CHBTimer m_stopPendingTimer;
    int m_stopPendingTimeOut;
    CHBTimer m_timerCC;
    int m_timeOutCC;
    CHBTimer m_timerE0;
    int m_timeOutE0;
    int m_f4;
    int m_f8;
    int m_fc;
    int m_100;
    int m_104;
    int m_108;
    int m_10c;
    unsigned long long m_110;
    int m_118;
    int m_11c;
    int m_120;
    int m_124;
    int m_128[2];
    int m_130;
    int m_134;
    int m_138;
    unsigned long long m_13c;
    unsigned long long m_144;
    unsigned long long m_14c;
    unsigned long long m_154;
    int m_15c;
    int m_160;
    int m_164;
};

class CPlaybackFileList {
public:
    CPlaybackFileList();

    int m_0[5];
};

class CPlaybackController;

class CPlaybackDmsBase {
public:
    CPlaybackDmsBase();
    virtual ~CPlaybackDmsBase();

    void *m_facade;
};

class CPlaybackDms : public CPlaybackDmsBase {
public:
    CPlaybackDms(CPlaybackController *owner, void *zone, int api);
    virtual ~CPlaybackDms();

    CPlaybackController *m_owner;
    void *m_zone;
    int m_api;
    CPlaybackFileList m_files;
    CPlaybackFileList m_previousFiles;
    void *m_result;
    int m_valid;
    unsigned long long m_currentFid;
    int m_pos;
    int m_predecessors;
    int m_successors;
    int m_skipViewValid;
};

struct CPlaybackConfig {
    int getSkipTimeOut() const { return m_skipTimeOut; }

    int m_0[7];
    int m_skipTimeOut;
};

class CPlaybackZone {
public:
    const CPlaybackConfig &getConfig() const { return *m_config; }

    char m_0[0x48];
    const CPlaybackConfig *m_config;
};

class CGMmeZoneController {
public:
    CGMmeZoneController(void *zone, int api);
    virtual ~CGMmeZoneController();
    virtual void onConnect();
    virtual void onDisconnect();
    virtual void onZoneEvent();

    CPlaybackZone *m_zone;
    int m_api;
};

class CPlaybackNotifier {
public:
    CPlaybackNotifier(CPlaybackController *owner, CPlaybackMainFSM *fsm, const CHBString *name);

    char m_0[912 - 556];
};

class CPlaybackController : public CGMmeZoneController, public CPlaybackMainActions, public CPlaybackSkipActions {
public:
    CPlaybackController(CPlaybackZone *zone, int api, const CHBString *name);
    virtual ~CPlaybackController();
    virtual void mainAction2();
    virtual void mainAction3();
    virtual void mainAction4();
    virtual void mainAction5();
    virtual void mainAction6();
    virtual void mainAction7();
    virtual void mainAction8();
    virtual void mainAction9();
    virtual void mainAction10();
    virtual void mainAction11();
    virtual void mainAction12();
    virtual void mainAction13();
    virtual void mainAction14();
    virtual void mainAction15();
    virtual void mainAction16();
    virtual void mainAction17();
    virtual void mainAction18();
    virtual void mainAction19();
    virtual void mainAction20();
    virtual void mainAction21();
    virtual void mainAction22();
    virtual void mainAction23();
    virtual void mainAction24();
    virtual void mainAction25();
    virtual void mainAction26();
    virtual void mainAction27();
    virtual void mainAction28();
    virtual void mainAction29();
    virtual void mainAction30();
    virtual void mainAction31();
    virtual void mainAction32();
    virtual void mainAction33();
    virtual void mainAction34();
    virtual void mainAction35();
    virtual void mainAction36();
    virtual void skipAction2();
    virtual void skipAction3();
    virtual void skipAction4();
    virtual void skipAction5();
    virtual void skipAction6();
    virtual void skipAction7();
    virtual void skipAction8();
    virtual void skipAction9();

    CPlaybackMainFSM m_mainFSM;
    CPlaybackSkipFSM m_skipFSM;
    CPlaybackNotifier m_notifier;
    CPlaybackDms m_dms;
    unsigned long long m_1004;
    int m_1012;
    int m_1016;
    int m_1020;
    int m_1024;
    int m_1028;
    int m_1032;
    int m_1036;
    int m_1040;
    unsigned long long m_1044;
    int m_1052;
    int m_1056;
    int m_1060;
    int m_1064;
    int m_1068;
    unsigned long long m_1072;
    int m_1080;
    unsigned long long m_1084;
    int m_1092[3];
    int m_1104;
};

CPlaybackSkipFSM::CPlaybackSkipFSM(CPlaybackSkipActions *actions)
    : m_actions(actions), m_state(Undefined), m_busy(0), m_timer(this), m_timeOut(500), m_index(0), m_94(0), m_98(0), m_a0(0), m_skipCounter(0)
{
    m_initial[GMmePlaybackSkip] = Idle;
    m_initial[Idle] = Undefined;
    m_initial[WaitIdle] = Undefined;
    m_initial[Requested] = RequestExecute;
    m_initial[RequestExecute] = Undefined;
    m_initial[RequestDelayed] = Undefined;
    m_initial[RequestNotPlayable] = Undefined;
    m_initial[WaitRequested] = Undefined;
    m_initial[Queue] = Undefined;
    m_initial[Undefined] = Undefined;
    traceSkipFSMQueue(this);
}

CPlaybackMainFSM::CPlaybackMainFSM(CPlaybackMainActions *actions)
    : m_actions(actions), m_state(Undefined), m_busy(0), m_stopPendingTimer(this), m_stopPendingTimeOut(1000), m_timerCC(this), m_timeOutCC(5000),
      m_timerE0(this), m_timeOutE0(1000), m_fc(0), m_10c(0), m_118(0), m_11c(0), m_120(0), m_124(0), m_130(0), m_134(0), m_138(0),
      m_15c(0), m_160(0), m_164(0)
{
    m_initial[GMmePlaybackMain] = Root;
    m_initial[Root] = NotConnected;
    m_initial[NotConnected] = NotConnectedDefault;
    m_initial[NotConnectedDefault] = Undefined;
    m_initial[NormalOperation] = Stop;
    m_initial[Stop] = StopEnter;
    m_initial[StopEnter] = Undefined;
    m_initial[StopRequested] = Undefined;
    m_initial[StopConfirmed] = Undefined;
    m_initial[Pause] = PauseEnter;
    m_initial[PauseEnter] = Undefined;
    m_initial[PauseRequested] = Undefined;
    m_initial[PauseConfirmed] = Undefined;
    m_initial[PauseRequestDelayed] = Undefined;
    m_initial[PauseRequestObsolete] = Undefined;
    m_initial[PauseUnexpectedStop] = Undefined;
    m_initial[Play] = PlayEnter;
    m_initial[PlayRequested] = Undefined;
    m_initial[PlayConfirmed] = Undefined;
    m_initial[PlayEnter] = Undefined;
    m_initial[PlayOnHold] = Undefined;
    m_initial[PlayExpectStop] = Undefined;
    m_initial[PlayUnexpectedStop] = Undefined;
    m_initial[PlayRequestObsolete] = Undefined;
    m_initial[PlayRequestDelayed] = Undefined;
    m_initial[FastSlow] = FastSlowEnter;
    m_initial[FastSlowRequested] = Undefined;
    m_initial[FastSlowConfirmed] = Undefined;
    m_initial[FastSlowEnter] = Undefined;
    m_initial[FastSlowOnHold] = Undefined;
    m_initial[FastSlowExpectStop] = Undefined;
    m_initial[FastSlowUnexpectedStop] = Undefined;
    m_initial[FastSlowUnexpectedPlay] = Undefined;
    m_initial[Error] = Undefined;
    m_initial[Undefined] = Undefined;
    traceMainFSMQueue(this);
}

CPlaybackDms::CPlaybackDms(CPlaybackController *owner, void *zone, int api)
    : m_owner(owner), m_zone(zone), m_api(api), m_result(0), m_valid(0), m_currentFid(0), m_pos(0), m_predecessors(0), m_successors(0), m_skipViewValid(0)
{
}

CPlaybackController::CPlaybackController(CPlaybackZone *zone, int api, const CHBString *name)
    : CGMmeZoneController(zone, api), m_mainFSM(this), m_skipFSM(this), m_notifier(this, &m_mainFSM, name), m_dms(this, zone, api),
      m_1004(0), m_1012(0), m_1016(0), m_1020(0), m_1024(0), m_1028(0), m_1032(0), m_1036(0), m_1040(0), m_1044(0),
      m_1052(0), m_1056(0), m_1060(0), m_1064(0), m_1068(0), m_1072(0), m_1080(0), m_1084(0), m_1092(), m_1104(0)
{
    m_mainFSM.init();
    m_skipFSM.init();
    m_skipFSM.setTimeOut(m_zone->getConfig().getSkipTimeOut());
}
