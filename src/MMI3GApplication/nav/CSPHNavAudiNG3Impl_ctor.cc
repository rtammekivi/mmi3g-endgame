/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CSPHNavAudiNG3ImplC1Ev=0x08575e3c _ZTV18CSPHNavAudiNG3Impl=0x09563cc0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CSPHNavigationC2Ev=0x0870c8e0 _ZN9CPresCtrlC2Ev=0x08075388 _ZN15CNavAppListenerC2Ev=0x08178e28 _ZN14CSGNavListenerC2Ev=0x08108aec _ZN14CDtcStatusStubC2Ev=0x0853ef08 _ZN17CNavVoiceListenerC2Ev=0x09068c50 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN23CNavPersistenceListenerC2Ev=0x08574510 _ZN27CSGErrorMemoryAppClientBaseC2EPKc=0x09029b84 _ZN20CErrorMemoryListenerC2Ev=0x0902da20 _ZN21CSPHNavLanguageObjectC1EP18CSPHNavAudiNG3Impl=0x08584d58 _ZN17CRouteDescriptionC1Ev=0x08569e24 _ZN14CSPHNavSDSCtrlC1EP18CSPHNavAudiNG3Impl=0x08598b74 _ZN12CNavSignCtrlC1EP18CSPHNavAudiNG3ImplRK9CHBString=0x085972dc _ZN14CSPHNavPoiCtrlC1EP18CSPHNavAudiNG3Impl=0x08594220 _ZN14CSPHNavRRDCtrlC1EP18CSPHNavAudiNG3Impl=0x08593064 _ZN16CSPHNavTraceCtrlC1EP18CSPHNavAudiNG3Impl=0x08591520 _ZN22CSPHNavRouteMemoryCtrlC1EP18CSPHNavAudiNG3Impl=0x0859015c _ZN23CSPHNavImportExportCtrlC1EP18CSPHNavAudiNG3Impl=0x08587ecc _ZN26CSPHNavPersistentRouteCtrlC1EP18CSPHNavAudiNG3Impl=0x08586540 _ZN14CRouteCostListC1Ev=0x080fe408 _ZN6CRouteC1Ev=0x0833eed4 _ZN22CTransformDescriptionsC1Ev=0x085cfef0 _ZN9CLocationC1Ev=0x08343ed8 _ZN18CRouteCostDistanceC1Ev=0x08338c74 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN21CManeuverDistanceDataC1Ev=0x08345548 _ZN15CNavTraceBufferC1EP18CSPHNavAudiNG3ImplPKc=0x0858ef1c _ZN19CPNavStreetIconTestC1EP18CSPHNavAudiNG3Impl=0x0859662c _ZN13CHBStringListC1Ev=0x080642b0 _ZN15CHBWorkerThreadC1EPKci=0x08c77d14 _ZN11CNavSpellerC1EP18CSPHNavAudiNG3ImplP11CNavAppCtrlP11CNavDevCtrl=0x0859e534 _ZN9CLiPoiFSMC1EP11CNavSpeller=0x085a4b00 _ZN8CDtcListC1Ev=0x08073e7c _ZN8CDtcListD1Ev=0x0804d504 */
#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCreate __asm__("d_09ce0a80");
extern const char s_sourceFile[] __asm__("s_0956413c");
extern const char s_noText[] __asm__("d_09564c30");
extern const char s_navPresCtrl[] __asm__("s_09565fb8");
extern const char s_errorMemory[] __asm__("s_09565fc4");
extern const char s_navAppCtrl[] __asm__("s_09565fd0");
extern const char s_navDevCtrl[] __asm__("s_09565fdc");
extern const char s_workerThread[] __asm__("s_09565fe8");

class CSPHNavAudiNG3Impl;

class CDtcList {
public:
    CDtcList();
    ~CDtcList();
    void append(const int &dtc) __asm__("FUN_0806bec8");

private:
    int m_0[4];
};

class CSPHNavigation {
public:
    CSPHNavigation();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void vfe8();
    virtual void vfec();
    virtual void vff0();
    virtual void vff4();
    virtual void vff8();
    virtual void vffc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16c();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17c();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18c();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19c();
    virtual void vf1a0();
    virtual void vf1a4();
    virtual void vf1a8();
    virtual void vf1ac();
    virtual void vf1b0();
    virtual void vf1b4();
    virtual void vf1b8();
    virtual void vf1bc();
    virtual void vf1c0();
    virtual void vf1c4();
    virtual void vf1c8();
    virtual void vf1cc();
    virtual void vf1d0();
    virtual void vf1d4();
    virtual void vf1d8();
    virtual void vf1dc();
    virtual void vf1e0();
    virtual void vf1e4();
    virtual void vf1e8();
    virtual void vf1ec();
    virtual void vf1f0();
    virtual void vf1f4();
    virtual void vf1f8();
    virtual void vf1fc();
    virtual void vf200();
    virtual void vf204();
    virtual void vf208();
    virtual void vf20c();
    virtual void vf210();
    virtual void vf214();
    virtual void vf218();
    virtual void vf21c();
    virtual void vf220();
    virtual void vf224();
    virtual void vf228();
    virtual void vf22c();
    virtual void vf230();
    virtual void vf234();
    virtual void vf238();
    virtual void vf23c();
    virtual void vf240();
    virtual void vf244();
    virtual void vf248();
    virtual void vf24c();
    virtual void vf250();
    virtual void vf254();
    virtual void vf258();
    virtual void vf25c();
    virtual void vf260();
    virtual void vf264();
    virtual void vf268();
    virtual void vf26c();
    virtual void vf270();
    virtual void vf274();
    virtual void vf278();
    virtual void vf27c();
    virtual void vf280();
    virtual void vf284();
    virtual void vf288();
    virtual void vf28c();
    virtual void vf290();
    virtual void vf294();
    virtual void vf298();
    virtual void vf29c();
    virtual void vf2a0();
    virtual void vf2a4();
    virtual void vf2a8();
    virtual void vf2ac();
    virtual void vf2b0();
    virtual void vf2b4();
    virtual void vf2b8();
    virtual void vf2bc();
    virtual void vf2c0();
    virtual void vf2c4();
    virtual void vf2c8();
    virtual void vf2cc();
    virtual void vf2d0();
    virtual void vf2d4();
    virtual void vf2d8();
    virtual void vf2dc();
    virtual void vf2e0();
    virtual void vf2e4();
    virtual void vf2e8();
    virtual void vf2ec();
    virtual void vf2f0();
    virtual void vf2f4();
    virtual void vf2f8();
    virtual void vf2fc();
    virtual void vf300();
    virtual void vf304();
    virtual void vf308();
    virtual void vf30c();
    virtual void vf310();
    virtual void vf314();
    virtual void vf318();
    virtual void vf31c();
    virtual void vf320();
    virtual void vf324();
    virtual void vf328();
    virtual void vf32c();
    virtual void vf330();
    virtual void vf334();
    virtual void vf338();
    virtual void vf33c();

private:
    int m_4[469];
};

class CPresCtrl {
public:
    CPresCtrl();
    virtual void vf00();
    virtual void vf04();

private:
    int m_4[4];
};

class CNavAppListener {
public:
    CNavAppListener();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();

private:
    int m_4[3];
};

class CSGNavListener {
public:
    CSGNavListener();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();

private:
    int m_4[3];
};

class CDtcStatusStub {
public:
    CDtcStatusStub();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();

private:
    int m_4[26];
};

class CNavVoiceListener {
public:
    CNavVoiceListener();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

private:
    int m_4[28];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();

private:
    int m_4[3];
};

class CNavPersistenceListener {
public:
    CNavPersistenceListener();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();

private:
    int m_4[3];
};

class CErrorMemoryNotifier {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();

private:
    int m_4[2];
};

class CErrorMemoryClient {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();

private:
    int m_4[3];
};

class CSGErrorMemoryAppClientBase : public CErrorMemoryClient, public CErrorMemoryNotifier {
public:
    CSGErrorMemoryAppClientBase(const char *name);
    void registerClient(const CDtcList &dtcs, const CHBString &name) __asm__("FUN_0856f7c8");
};

class CErrorMemoryListener {
public:
    CErrorMemoryListener();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();

private:
    int m_4[26];
};

class CSPHNavLanguageObject {
public:
    CSPHNavLanguageObject(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[48];
};

class CRouteDescription {
public:
    CRouteDescription();

private:
    int m_0[35];
};

class CSPHNavSDSCtrl {
public:
    CSPHNavSDSCtrl(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[59];
};

class CNavSignCtrl {
public:
    CNavSignCtrl(CSPHNavAudiNG3Impl *presenter, const CHBString &variant);

private:
    int m_0[16];
};

class CSPHNavPoiCtrl {
public:
    CSPHNavPoiCtrl(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[46];
};

class CSPHNavRRDCtrl {
public:
    CSPHNavRRDCtrl(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[67];
};

class CSPHNavTraceCtrl {
public:
    CSPHNavTraceCtrl(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[13];
};

class CSPHNavRouteMemoryCtrl {
public:
    CSPHNavRouteMemoryCtrl(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[10];
};

class CSPHNavImportExportCtrl {
public:
    CSPHNavImportExportCtrl(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[14];
};

class CSPHNavPersistentRouteCtrl {
public:
    CSPHNavPersistentRouteCtrl(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[28];
};

class CRouteCostList {
public:
    CRouteCostList();

private:
    int m_0[95];
};

class CRoute {
public:
    CRoute();

private:
    int m_0[34];
};

class CTransformDescriptions {
public:
    CTransformDescriptions();

private:
    int m_0[26];
};

class CLocation {
public:
    CLocation();

private:
    int m_0[8];
};

class CRouteCostDistance {
public:
    CRouteCostDistance();

private:
    int m_0[7];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    int m_0[4];
};

class CManeuverDistanceData {
public:
    CManeuverDistanceData();

private:
    int m_0[4];
};

class CNavTraceBuffer {
public:
    CNavTraceBuffer(CSPHNavAudiNG3Impl *presenter, const char *variant);

private:
    int m_0[280];
};

class CPNavStreetIconTest {
public:
    CPNavStreetIconTest(CSPHNavAudiNG3Impl *presenter);

private:
    int m_0[46];
};

class CHBStringList {
public:
    CHBStringList();

private:
    int m_0[4];
};

class CHBWorkerThread {
public:
    CHBWorkerThread(const char *name, int priority);

private:
    int m_0[10];
};

class CNavAppCtrl {
public:
    static CNavAppCtrl *getInstance(const char *name) __asm__("FUN_0817550c");
    void request(unsigned id, CNavAppListener *listener) __asm__("FUN_08175598");
};

class CNavDevCtrl {
public:
    static CNavDevCtrl *getInstance(const char *name) __asm__("FUN_08105b50");
    void request(unsigned id, CSGNavListener *listener) __asm__("FUN_08105c50");
};

class CLiPoiFSM;

class CNavSpeller {
public:
    CNavSpeller(CSPHNavAudiNG3Impl *presenter, CNavAppCtrl *app, CNavDevCtrl *device);
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void setTask(CLiPoiFSM *task);

private:
    int m_4[4];
};

class CLiPoiFSM {
public:
    void setTown(const CHBString &town) { m_town = town; }
    void setStreet(const CHBString &street) { m_street = street; }
    void setInitial(const int &on) { m_isInitial = on; }
    void setEnabled(const int &on) { m_isEnabled = on; }
    void setListEnabled(const int &on) { m_isListEnabled = on; }
    void setState(const int &state) { m_state = state; }
    CLiPoiFSM(CNavSpeller *speller);
    void start() __asm__("FUN_085a47f0");

    int m_0[59];
    int m_isEnabled;
    int m_isInitial;
    int m_244;
    int m_state;
    CHBString m_town;
    CHBString m_street;
    int m_260[18];
    int m_isListEnabled;
    int m_336[123];
};

const char *const *hmiVar() __asm__("FUN_0804d424");
inline const char *hmiVariant() { return *hmiVar(); }
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

inline CSPHNavAudiNG3Impl *self(CSPHNavAudiNG3Impl *p) { return p; }

class CSPHNavAudiNG3Impl : public CSPHNavigation,
                           public CPresCtrl,
                           public CNavAppListener,
                           public CSGNavListener,
                           public CDtcStatusStub,
                           public CNavVoiceListener,
                           public CHBTimerListener,
                           public CNavPersistenceListener,
                           public CSGErrorMemoryAppClientBase,
                           public CErrorMemoryListener {
public:
    CSPHNavAudiNG3Impl();
    void setGuidanceState(const int &state) __asm__("FUN_08571050");
    void setNavigationState(const int &state) __asm__("FUN_0870fff0");

private:
    CNavAppCtrl *m_device;
    CNavDevCtrl *m_voice;
    int m_2332[5];
    CSPHNavLanguageObject m_language;
    int m_2544;
    CRouteDescription m_route;
    CHBString m_2688;
    int m_isInputAutoSelected;
    int m_hasReturnCode;
    CHBString m_2700;
    CNavSpeller *m_speller;
    CLiPoiFSM *m_spellerTask;
    CSPHNavSDSCtrl m_sds;
    CNavSignCtrl m_signs;
    CSPHNavPoiCtrl m_poi;
    CSPHNavRRDCtrl m_rrd;
    CSPHNavTraceCtrl m_trace;
    CSPHNavRouteMemoryCtrl m_routeMemory;
    CSPHNavImportExportCtrl m_importExport;
    CSPHNavPersistentRouteCtrl m_persistentRoute;
    CRouteCostList m_originalCosts;
    CRouteCostList m_changedCosts;
    int m_reachedDestination;
    int m_4488;
    int m_latitude;
    int m_longitude;
    int m_routeCount;
    CRoute m_requestedRoute;
    int m_4640;
    CTransformDescriptions m_currentDescription;
    CLocation m_detail;
    int m_sortOrder;
    CRouteCostDistance m_costDistance;
    int m_isCostListChanged;
    int m_isCostPositionChanged;
    int m_isCostDistanceChanged;
    int m_previousLiUpdate;
    int m_isDistanceSent;
    int m_isTimeSent;
    int m_isAirDistanceSent;
    CHBTimer m_distanceTimer;
    CHBTimer m_airDistanceTimer;
    CManeuverDistanceData m_maneuverDistance;
    int m_distanceToDestination;
    int m_timeToDestination;
    int m_airDistanceToDestination;
    int m_signCount;
    int m_4904;
    int m_4908;
    int m_4912;
    CHBWorkerThread *m_jobQueue;
    int m_maximumSatelliteTime;
    int m_satelliteTime;
    CNavTraceBuffer m_4928;
    int m_guidanceMode;
    CHBString m_routeOptions;
    int m_isRouteRequested;
    CPNavStreetIconTest m_iconTest;
    int m_isPoiListEnabled;
    int m_isPoiListDisabled;
    int m_6252;
    int m_routeOptionsState;
    int m_selectionCriterion;
    CHBStringList m_aclineQueue;
    CHBTimer m_aclineTimer;
    int m_isAclineBusy;
};

extern CSPHNavAudiNG3Impl *navAudiNG3 __asm__("d_09a37a64");
void readPersistence(CNavPersistenceListener *listener) __asm__("FUN_0856f964");

CSPHNavAudiNG3Impl::CSPHNavAudiNG3Impl()
    : CSGErrorMemoryAppClientBase(s_errorMemory),
      m_device(CNavAppCtrl::getInstance(s_navAppCtrl)),
      m_voice(CNavDevCtrl::getInstance(s_navDevCtrl)),
      m_language(this),
      m_2544(0),
      m_isInputAutoSelected(0),
      m_hasReturnCode(0),
      m_2700(s_noText),
      m_sds(this),
      m_signs(this, hmiVariant()),
      m_poi(this),
      m_rrd(this),
      m_trace(this),
      m_routeMemory(this),
      m_importExport(this),
      m_persistentRoute(this),
      m_reachedDestination(-1),
      m_4488(0),
      m_latitude(0),
      m_longitude(0),
      m_routeCount(0),
      m_sortOrder(0),
      m_isCostListChanged(0),
      m_isCostPositionChanged(0),
      m_isCostDistanceChanged(0),
      m_previousLiUpdate(1),
      m_isDistanceSent(0),
      m_isTimeSent(0),
      m_isAirDistanceSent(0),
      m_distanceTimer(this),
      m_airDistanceTimer(self(this)),
      m_distanceToDestination(0),
      m_timeToDestination(0),
      m_airDistanceToDestination(0),
      m_signCount(0),
      m_4904(0),
      m_4908(0),
      m_4912(0),
      m_jobQueue(new CHBWorkerThread(s_workerThread, 0)),
      m_maximumSatelliteTime(0),
      m_satelliteTime(0),
      m_4928(this, hmiVariant()),
      m_guidanceMode(2),
      m_isRouteRequested(0),
      m_iconTest(this),
      m_isPoiListEnabled(0),
      m_isPoiListDisabled(0),
      m_6252(-1),
      m_routeOptionsState(0),
      m_selectionCriterion(0),
      m_aclineTimer(self(this)),
      m_isAclineBusy(0)
{
    navAudiNG3 = this;
    m_speller = 0;
    if (!(m_speller = new CNavSpeller(this, m_device, m_voice)))
        hbAssertFailed(184, s_sourceFile);
    m_spellerTask = 0;
    if (!(m_spellerTask = new CLiPoiFSM(m_speller)))
        hbAssertFailed(188, s_sourceFile);
    m_spellerTask->start();
    m_spellerTask->setInitial(1);
    m_spellerTask->setEnabled(1);
    m_spellerTask->setListEnabled(1);
    m_spellerTask->setTown(CHBString(s_noText));
    m_spellerTask->setStreet(CHBString(s_noText));
    m_spellerTask->setState(0);
    m_speller->setTask(m_spellerTask);
    m_2332[0] = 0;
    m_2332[1] = 0;
    m_2332[2] = 0;
    m_2332[3] = 0;
    m_2332[4] = 0;
    CHBTrace trace(&traceCreate);
    CDtcList dtcs;
    dtcs.append(78);
    registerClient(dtcs, s_navPresCtrl);
    m_device->request(0xc0000023, this);
    m_device->request(0xc0000024, this);
    m_device->request(0xc0000022, this);
    m_device->request(0xc000002e, this);
    m_device->request(0xc0000007, this);
    m_device->request(0xc000001f, this);
    m_device->request(0xc000002a, this);
    m_device->request(0xc0000013, this);
    m_device->request(0xc0000010, this);
    m_device->request(0xc0000019, this);
    m_device->request(0xc0000050, this);
    m_device->request(0xc0000051, this);
    m_device->request(0xc0000012, this);
    m_device->request(0xc0000021, this);
    m_device->request(0xc0000020, this);
    m_device->request(0xc0000017, this);
    m_device->request(0xc0000016, this);
    m_device->request(0xc0000014, this);
    m_device->request(0xc000001b, this);
    m_device->request(0xc000001e, this);
    m_device->request(0xc0000026, this);
    m_device->request(0xc0000027, this);
    m_device->request(0xc0000028, this);
    m_device->request(0xc0000025, this);
    m_device->request(0xc0000011, this);
    m_device->request(0xc0000015, this);
    m_device->request(0xc000001a, this);
    m_device->request(0xc0000031, this);
    m_device->request(0xc0000033, this);
    m_device->request(0xc000003c, this);
    m_device->request(0xc000003d, this);
    m_device->request(0xc000002f, this);
    m_device->request(0xc0000035, this);
    m_device->request(0xc000003b, this);
    m_device->request(0xc0000030, this);
    m_device->request(0xc0000034, this);
    m_device->request(0xc000003a, this);
    m_device->request(0xc0000039, this);
    m_device->request(0xc0000036, this);
    m_device->request(0xc0000038, this);
    m_device->request(0xc0000037, this);
    m_device->request(0xc0000009, this);
    m_device->request(0xc0000004, this);
    m_device->request(0xc0000001, this);
    m_device->request(0xc0000002, this);
    m_device->request(0xc000000c, this);
    m_device->request(0xc000000b, this);
    m_device->request(0xc000000a, this);
    m_device->request(0xc000000f, this);
    m_device->request(0xc0000006, this);
    m_device->request(0xc0000005, this);
    m_device->request(0xc0000057, this);
    m_device->request(0xc0000056, this);
    m_device->request(0xc0000040, this);
    m_device->request(0xc0000003, this);
    m_device->request(0xc000000d, this);
    m_device->request(0xc0000041, this);
    m_device->request(0xc000003f, this);
    m_device->request(0xc000004c, this);
    m_device->request(0xc000004e, this);
    m_device->request(0x8000000b, this);
    m_device->request(0xc000005b, this);
    m_device->request(0xc000005d, this);
    m_voice->request(0xc0000022, this);
    m_voice->request(0xc0000023, this);
    m_voice->request(0xc000000e, this);
    m_voice->request(0xc0000031, this);
    m_voice->request(0xc0000009, this);
    m_voice->request(0xc0000043, this);
    m_voice->request(0xc0000000, this);
    m_voice->request(0xc0000034, this);
    m_voice->request(0xc0000036, this);
    m_voice->request(0xc0000037, this);
    m_voice->request(0xc000003c, this);
    m_voice->request(0xc0000030, this);
    m_voice->request(0xc0000027, this);
    m_voice->request(0xc0000028, this);
    m_voice->request(0xc000003a, this);
    m_voice->request(0xc000002a, this);
    m_voice->request(0xc0000045, this);
    m_voice->request(0xc0000029, this);
    setGuidanceState(0);
    setNavigationState(0);
    readPersistence(this);
}
