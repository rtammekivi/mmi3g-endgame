/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CBthsBaseC2Ev=0x0913fbc8 _ZN9CBthsBaseD2Ev=0x0913fc18 _ZN14CTelephonyStubC2EPKc=0x087307e0 _ZN14CTelephonyStubD2Ev=0x0873084c _ZN14CBluetoothStubC2EPKc=0x0913ad9c _ZN14CBluetoothStubD2Ev=0x0913ae08 _ZN11CCradleStubC2EPKc=0x09138264 _ZN11CCradleStubD2Ev=0x091382d0 _ZN10COnOffStubC2EPKc=0x0919c984 _ZN10COnOffStubD2Ev=0x0919c9f0 _ZN14CBthsApiAccessC2Ev=0x08fbd1c8 _ZN14CBthsApiAccessD2Ev=0x08fbce74 _ZN13CPresCtrlBaseC2Ev=0x08075388 _ZN13CPresCtrlBaseD2Ev=0x080753b4 _ZN14CBthsPhoneBookC1EP12CBthsHandler=0x08839a28 _ZN14CBthsPhoneBookD1Ev=0x08839864 _ZN14CBthsConverterC1Ev=0x08835e94 _ZN14CBthsConverterD1Ev=0x08835ee8 _ZN8CBthsSmsC1EP12CBthsHandler=0x08834c10 _ZN8CBthsSmsD1Ev=0x08834154 _ZN16CBthsPersistenceC1EP12CBthsHandler=0x0882f498 _ZN16CBthsPersistenceD1Ev=0x0882f560 _ZN12SVersionInfoC1Ev=0x08826898 _ZN12SVersionInfoD1Ev=0x08826210 _ZN10CBthsTimerC1EP14CTimerListener=0x08094968 _ZN10CBthsTimerD1Ev=0x08094ab4 _ZTV12CBthsHmiCtrl=0x09658fe0 _ZN12CBthsHmiCtrlC1Ev=0x088268e4 _ZN12CBthsHmiCtrlD1Ev=0x0882663c _ZN12CBthsHmiCtrlD0Ev=0x0882632c _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface

#include "CHBTrace.h"

class CBthsHandler;

CBthsHandler *bthsHandler(void *owner) __asm__("FUN_088251b8") __attribute__((const));

class CBthsBase {
public:
    CBthsBase();
    virtual ~CBthsBase();
    virtual void baseSlot2();
    virtual void baseSlot3();
    virtual void sendCradleState(const int &state) __asm__("FUN_09140284");
    virtual void baseEvent0(); virtual void baseEvent1(); virtual void baseEvent2(); virtual void baseEvent3(); virtual void baseEvent4(); virtual void baseEvent5();
    virtual void baseEvent6(); virtual void baseEvent7(); virtual void baseEvent8(); virtual void baseEvent9(); virtual void baseEvent10(); virtual void baseEvent11();
    virtual void baseEvent12(); virtual void baseEvent13(); virtual void baseEvent14(); virtual void baseEvent15(); virtual void baseEvent16(); virtual void baseEvent17();
    virtual void baseEvent18(); virtual void baseEvent19(); virtual void baseEvent20(); virtual void baseEvent21(); virtual void baseEvent22(); virtual void baseEvent23();
    virtual void baseEvent24(); virtual void baseEvent25(); virtual void baseEvent26(); virtual void baseEvent27(); virtual void baseEvent28(); virtual void baseEvent29();
    virtual void baseEvent30(); virtual void baseEvent31(); virtual void baseEvent32(); virtual void baseEvent33(); virtual void baseEvent34(); virtual void baseEvent35();
    virtual void baseEvent36(); virtual void baseEvent37(); virtual void baseEvent38(); virtual void baseEvent39(); virtual void baseEvent40(); virtual void baseEvent41();
    virtual void baseEvent42(); virtual void baseEvent43(); virtual void baseEvent44(); virtual void baseEvent45(); virtual void baseEvent46(); virtual void baseEvent47();
    virtual void baseEvent48(); virtual void baseEvent49(); virtual void baseEvent50(); virtual void baseEvent51(); virtual void baseEvent52(); virtual void baseEvent53();
    virtual void baseEvent54(); virtual void baseEvent55(); virtual void baseEvent56(); virtual void baseEvent57(); virtual void baseEvent58(); virtual void baseEvent59();
    virtual void baseEvent60(); virtual void baseEvent61(); virtual void baseEvent62(); virtual void baseEvent63(); virtual void baseEvent64(); virtual void baseEvent65();
    virtual void baseEvent66(); virtual void baseEvent67(); virtual void baseEvent68(); virtual void baseEvent69(); virtual void baseEvent70(); virtual void baseEvent71();
    virtual void baseEvent72(); virtual void baseEvent73(); virtual void baseEvent74(); virtual void baseEvent75(); virtual void baseEvent76(); virtual void baseEvent77();
    virtual void baseEvent78(); virtual void baseEvent79(); virtual void baseEvent80(); virtual void baseEvent81(); virtual void baseEvent82(); virtual void baseEvent83();
    virtual void baseEvent84(); virtual void baseEvent85(); virtual void baseEvent86(); virtual void baseEvent87(); virtual void baseEvent88(); virtual void baseEvent89();
    virtual void baseEvent90(); virtual void baseEvent91(); virtual void baseEvent92(); virtual void baseEvent93(); virtual void baseEvent94(); virtual void baseEvent95();
    virtual void baseEvent96(); virtual void baseEvent97(); virtual void baseEvent98(); virtual void baseEvent99(); virtual void baseEvent100(); virtual void baseEvent101();
    virtual void baseEvent102(); virtual void baseEvent103(); virtual void baseEvent104(); virtual void baseEvent105(); virtual void baseEvent106(); virtual void baseEvent107();
    virtual void baseEvent108(); virtual void baseEvent109(); virtual void baseEvent110(); virtual void baseEvent111(); virtual void baseEvent112(); virtual void baseEvent113();
    virtual void baseEvent114(); virtual void baseEvent115(); virtual void baseEvent116(); virtual void baseEvent117(); virtual void baseEvent118(); virtual void baseEvent119();
    virtual void baseEvent120();

    int m_4[40];
};

class CTelephonyStubSlots {
public:
    virtual ~CTelephonyStubSlots();
    virtual void telephonyStubSlot0(); virtual void telephonyStubSlot1(); virtual void telephonyStubSlot2(); virtual void telephonyStubSlot3(); virtual void telephonyStubSlot4(); virtual void telephonyStubSlot5();
    virtual void telephonyStubSlot6(); virtual void telephonyStubSlot7(); virtual void telephonyStubSlot8(); virtual void telephonyStubSlot9(); virtual void telephonyStubSlot10(); virtual void telephonyStubSlot11();
    virtual void telephonyStubSlot12(); virtual void telephonyStubSlot13(); virtual void telephonyStubSlot14(); virtual void telephonyStubSlot15(); virtual void telephonyStubSlot16(); virtual void telephonyStubSlot17();
    virtual void telephonyStubSlot18(); virtual void telephonyStubSlot19(); virtual void telephonyStubSlot20(); virtual void telephonyStubSlot21(); virtual void telephonyStubSlot22(); virtual void telephonyStubSlot23();
    virtual void telephonyStubSlot24(); virtual void telephonyStubSlot25(); virtual void telephonyStubSlot26(); virtual void telephonyStubSlot27(); virtual void telephonyStubSlot28(); virtual void telephonyStubSlot29();
    virtual void telephonyStubSlot30(); virtual void telephonyStubSlot31(); virtual void telephonyStubSlot32(); virtual void telephonyStubSlot33(); virtual void telephonyStubSlot34(); virtual void telephonyStubSlot35();
    virtual void telephonyStubSlot36(); virtual void telephonyStubSlot37(); virtual void telephonyStubSlot38(); virtual void telephonyStubSlot39(); virtual void telephonyStubSlot40(); virtual void telephonyStubSlot41();
    virtual void telephonyStubSlot42(); virtual void telephonyStubSlot43(); virtual void telephonyStubSlot44(); virtual void telephonyStubSlot45(); virtual void telephonyStubSlot46(); virtual void telephonyStubSlot47();
    virtual void telephonyStubSlot48(); virtual void telephonyStubSlot49(); virtual void telephonyStubSlot50(); virtual void telephonyStubSlot51(); virtual void telephonyStubSlot52(); virtual void telephonyStubSlot53();
    virtual void telephonyStubSlot54(); virtual void telephonyStubSlot55(); virtual void telephonyStubSlot56(); virtual void telephonyStubSlot57(); virtual void telephonyStubSlot58(); virtual void telephonyStubSlot59();
    virtual void telephonyStubSlot60(); virtual void telephonyStubSlot61(); virtual void telephonyStubSlot62(); virtual void telephonyStubSlot63(); virtual void telephonyStubSlot64(); virtual void telephonyStubSlot65();
    virtual void telephonyStubSlot66(); virtual void telephonyStubSlot67(); virtual void telephonyStubSlot68(); virtual void telephonyStubSlot69(); virtual void telephonyStubSlot70();

    int m_4[3];
};

class CTelephonyStubListener {
public:
    virtual ~CTelephonyStubListener();
    virtual void telephonyStubEvent0(); virtual void telephonyStubEvent1();

    int m_4[2];
};

class CTelephonyStub : public CTelephonyStubSlots, public CTelephonyStubListener {
public:
    CTelephonyStub(const char *owner);
    virtual ~CTelephonyStub();
    void notify(unsigned id, int on) __asm__("FUN_087309c8");
};

class CBluetoothStubSlots {
public:
    virtual ~CBluetoothStubSlots();
    virtual void bluetoothStubSlot0(); virtual void bluetoothStubSlot1(); virtual void bluetoothStubSlot2(); virtual void bluetoothStubSlot3(); virtual void bluetoothStubSlot4(); virtual void bluetoothStubSlot5();
    virtual void bluetoothStubSlot6(); virtual void bluetoothStubSlot7(); virtual void bluetoothStubSlot8(); virtual void bluetoothStubSlot9(); virtual void bluetoothStubSlot10();

    int m_4[3];
};

class CBluetoothStubListener {
public:
    virtual ~CBluetoothStubListener();
    virtual void bluetoothStubEvent0(); virtual void bluetoothStubEvent1();

    int m_4[2];
};

class CBluetoothStub : public CBluetoothStubSlots, public CBluetoothStubListener {
public:
    CBluetoothStub(const char *owner);
    virtual ~CBluetoothStub();
    void notify(unsigned id, int on) __asm__("FUN_0913af84");
};

class CCradleStubSlots {
public:
    virtual ~CCradleStubSlots();
    virtual void cradleStubSlot0(); virtual void cradleStubSlot1(); virtual void cradleStubSlot2(); virtual void cradleStubSlot3(); virtual void cradleStubSlot4(); virtual void cradleStubSlot5();
    virtual void cradleStubSlot6(); virtual void cradleStubSlot7(); virtual void cradleStubSlot8(); virtual void cradleStubSlot9(); virtual void cradleStubSlot10(); virtual void cradleStubSlot11();
    virtual void cradleStubSlot12(); virtual void cradleStubSlot13(); virtual void cradleStubSlot14(); virtual void cradleStubSlot15(); virtual void cradleStubSlot16(); virtual void cradleStubSlot17();
    virtual void cradleStubSlot18(); virtual void cradleStubSlot19(); virtual void cradleStubSlot20(); virtual void cradleStubSlot21(); virtual void cradleStubSlot22(); virtual void cradleStubSlot23();
    virtual void cradleStubSlot24(); virtual void cradleStubSlot25();

    int m_4[3];
};

class CCradleStubListener {
public:
    virtual ~CCradleStubListener();
    virtual void cradleStubEvent0(); virtual void cradleStubEvent1();

    int m_4[2];
};

class CCradleStub : public CCradleStubSlots, public CCradleStubListener {
public:
    CCradleStub(const char *owner);
    virtual ~CCradleStub();
};

class COnOffStubSlots {
public:
    virtual ~COnOffStubSlots();
    virtual void onOffStubSlot0(); virtual void onOffStubSlot1(); virtual void onOffStubSlot2(); virtual void onOffStubSlot3(); virtual void onOffStubSlot4(); virtual void onOffStubSlot5();
    virtual void onOffStubSlot6(); virtual void onOffStubSlot7();

    int m_4[3];
};

class COnOffStubListener {
public:
    virtual ~COnOffStubListener();
    virtual void onOffStubEvent0(); virtual void onOffStubEvent1();

    int m_4[2];
};

class COnOffStub : public COnOffStubSlots, public COnOffStubListener {
public:
    COnOffStub(const char *owner);
    virtual ~COnOffStub();
    void notify(unsigned id, int on) __asm__("FUN_0919cb6c");
};

class CBthsRequestSlots {
public:
    virtual ~CBthsRequestSlots();
    virtual void requestSlot0(); virtual void requestSlot1(); virtual void requestSlot2(); virtual void requestSlot3(); virtual void requestSlot4(); virtual void requestSlot5();
    virtual void requestSlot6(); virtual void requestSlot7(); virtual void requestSlot8(); virtual void requestSlot9(); virtual void requestSlot10(); virtual void requestSlot11();
    virtual void requestSlot12(); virtual void requestSlot13(); virtual void requestSlot14(); virtual void requestSlot15(); virtual void requestSlot16(); virtual void requestSlot17();
    virtual void requestSlot18(); virtual void requestSlot19(); virtual void requestSlot20(); virtual void requestSlot21(); virtual void requestSlot22(); virtual void requestSlot23();
    virtual void requestSlot24(); virtual void requestSlot25(); virtual void requestSlot26(); virtual void requestSlot27(); virtual void requestSlot28(); virtual void requestSlot29();
    virtual void requestSlot30(); virtual void requestSlot31(); virtual void requestSlot32(); virtual void requestSlot33(); virtual void requestSlot34(); virtual void requestSlot35();
    virtual void requestSlot36(); virtual void requestSlot37(); virtual void requestSlot38(); virtual void requestSlot39(); virtual void requestSlot40(); virtual void requestSlot41();
    virtual void requestSlot42(); virtual void requestSlot43(); virtual void requestSlot44(); virtual void requestSlot45(); virtual void requestSlot46(); virtual void requestSlot47();
    virtual void requestSlot48(); virtual void requestSlot49(); virtual void requestSlot50(); virtual void requestSlot51(); virtual void requestSlot52(); virtual void requestSlot53();
    virtual void requestSlot54(); virtual void requestSlot55(); virtual void requestSlot56(); virtual void requestSlot57(); virtual void requestSlot58(); virtual void requestSlot59();
    virtual void requestSlot60(); virtual void requestSlot61(); virtual void requestSlot62(); virtual void requestSlot63(); virtual void requestSlot64(); virtual void requestSlot65();
    virtual void requestSlot66(); virtual void requestSlot67(); virtual void requestSlot68(); virtual void requestSlot69(); virtual void requestSlot70(); virtual void requestSlot71();
    virtual void requestSlot72(); virtual void requestSlot73(); virtual void requestSlot74(); virtual void requestSlot75(); virtual void requestSlot76(); virtual void requestSlot77();
    virtual void requestSlot78(); virtual void requestSlot79(); virtual void requestSlot80(); virtual void requestSlot81(); virtual void requestSlot82(); virtual void requestSlot83();
    virtual void requestSlot84(); virtual void requestSlot85(); virtual void requestSlot86(); virtual void requestSlot87(); virtual void requestSlot88(); virtual void requestSlot89();
    virtual void requestSlot90(); virtual void requestSlot91(); virtual void requestSlot92(); virtual void requestSlot93(); virtual void requestSlot94(); virtual void requestSlot95();
    virtual void requestSlot96(); virtual void requestSlot97(); virtual void requestSlot98(); virtual void requestSlot99(); virtual void requestSlot100(); virtual void requestSlot101();
};

class CTimerListener {
public:
    virtual ~CTimerListener();
    virtual void processTimerEvent();

    int m_4[3];
};

class CBthsApiAccess : public CBthsRequestSlots, public CTimerListener {
public:
    CBthsApiAccess();
    virtual ~CBthsApiAccess();
    int bthsId() const { return m_bthsId; }

    unsigned char m_bthsId;
    int m_18[19];
};

class CPresCtrlBase {
public:
    CPresCtrlBase();
    virtual ~CPresCtrlBase();
    virtual void presCtrlSlot0();

    int m_4[4];
};

class CBthsPhoneBook {
public:
    CBthsPhoneBook(CBthsHandler *handler);
    ~CBthsPhoneBook();

    int m_0[195];
};

class CBthsConverter {
public:
    CBthsConverter();
    ~CBthsConverter();

    int m_0[5];
};

class CBthsSms {
public:
    CBthsSms(CBthsHandler *handler);
    ~CBthsSms();

    int m_0[36];
};

class CBthsPersistence {
public:
    CBthsPersistence(CBthsHandler *handler);
    ~CBthsPersistence();

    int m_0[15];
};

struct SVersionInfo {
    SVersionInfo();
    ~SVersionInfo();

    int m_0[21];
};

class CBthsTimer {
public:
    CBthsTimer(CTimerListener *listener);
    ~CBthsTimer();

    int m_0[4];
};

class CBthsUpdater {
public:
    virtual ~CBthsUpdater();
};

class CBthsHmiCtrl : public CBthsBase,
                     public CTelephonyStub,
                     public CBluetoothStub,
                     public CCradleStub,
                     public COnOffStub,
                     public CBthsApiAccess,
                     public CPresCtrlBase {
public:
    CBthsHmiCtrl();
    virtual ~CBthsHmiCtrl();

    CBthsPhoneBook m_phoneBook;
    CBthsConverter m_converter;
    CBthsSms m_sms;
    CBthsUpdater *m_updater;
    CBthsPersistence m_persistence;
    int m_57c[2];
    unsigned char m_durationUpdates;
    unsigned char m_bthsNumber;
    int m_userData;
    int m_state;
    unsigned char m_dialId;
    int m_maxOperators;
    int m_audioRequest;
    CBthsTimer *m_timer;
    CBthsTimer *m_serviceTimer;
    int m_testState;
    int m_started;
    int m_powerState;
    SVersionInfo m_version;
    int m_localSimState;
    int m_simState;
    int m_inconsistent;
    int m_lockState;
    int m_callActive;
};

extern const CHBTraceInfo traceConstructor __asm__("d_09cfcf2c");
extern const CHBTraceInfo traceDestructor __asm__("d_09cfcf20");
extern const char ownerTelephony[] __asm__("s_0965a7d8");
extern const char ownerBluetooth[] __asm__("s_0965a7ec");
extern const char ownerOnOff[] __asm__("s_0965a800");
extern const char msgConstructor[] __asm__("s_0965a810");
extern const char msgDestructor[] __asm__("s_0965a7b4");

CBthsHmiCtrl::CBthsHmiCtrl()
    : CTelephonyStub(ownerTelephony), CBluetoothStub(ownerBluetooth), CCradleStub(ownerBluetooth),
      COnOffStub(ownerOnOff), m_phoneBook(bthsHandler(this)), m_sms(bthsHandler(this)), m_updater(0),
      m_persistence(bthsHandler(this)), m_durationUpdates(0), m_bthsNumber(0), m_userData(0), m_state(-1), m_dialId(0),
      m_maxOperators(0), m_audioRequest(0), m_timer(0), m_serviceTimer(0), m_started(0), m_powerState(0),
      m_localSimState(0), m_simState(0), m_inconsistent(0), m_lockState(8), m_callActive(0)
{
    CHBTrace trace(&traceConstructor);
    trace.info(msgConstructor, m_bthsId);
    m_timer = new CBthsTimer(this);
    m_serviceTimer = new CBthsTimer(this);
    m_testState = 0;
    CBthsBase::sendCradleState(1);
}

CBthsHmiCtrl::~CBthsHmiCtrl()
{
    CHBTrace trace(&traceDestructor);
    trace.info(msgDestructor, m_bthsId);
    CTelephonyStub::notify(0xc000000a, 0);
    CTelephonyStub::notify(0xc0000002, 0);
    CTelephonyStub::notify(0xc0000000, 0);
    CTelephonyStub::notify(0xc0000001, 0);
    CBluetoothStub::notify(0xc0000004, 0);
    COnOffStub::notify(0xc0000000, 0);
    CTelephonyStub::notify(0xc0000010, 0);
    CBthsHmiCtrl *self = this;
    CTelephonyStub *telephony = self;
    telephony->notify(0xc0000013, 0);
    delete m_updater;
    delete m_timer;
    delete m_serviceTimer;
}
