/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZTV14COnOffPresCtrl=0x096a69f0 _ZTV16CPackageListener=0x096a6d74 _ZN14COnOffPresCtrlC1Ev=0x088db450 _ZN14COnOffPresCtrlD1Ev=0x088daf9c _ZN14COnOffPresCtrlD0Ev=0x088da96c _ZN11COnOffOwnerC2Ev=0x08c74398 _ZN11COnOffOwnerD2Ev=0x08c742d0 _ZN13CPresCtrlBaseC2Ev=0x08075388 _ZN13CPresCtrlBaseD2Ev=0x080753b4 _ZN9CListenerC2Ev=0x09217968 _ZN9CListenerD2Ev=0x09217914 _ZN19CPowerStateListenerC2Ev=0x0919ccf8 _ZN19CPowerStateListenerD2Ev=0x0919cd2c _ZN16CStartupListenerC2Ev=0x091b13dc _ZN16CStartupListenerD2Ev=0x091b1430 _ZN11COnOffProxyC2EPKc=0x08c5626c _ZN11COnOffProxyD2Ev=0x08c562d8 _ZN12CPersistenceC2Ev=0x08527134 _ZN12CPersistenceD2Ev=0x08527160 _ZN14CNaviSubSystemC2EPKc=0x08df6444 _ZN14CNaviSubSystemD2Ev=0x08df64a0 _ZN16CDevCtrlListenerC2Ev=0x0876c280 _ZN16CDevCtrlListenerD2Ev=0x0876c2a4 _ZN18CPersistenceClientC2Ev=0x0871a370 _ZN18CPersistenceClientD2Ev=0x0871a394 _ZN17CKeyPanelListenerC2Ev=0x087087dc _ZN17CKeyPanelListenerD2Ev=0x08708800 _ZN11CBtListenerC2Ev=0x0913a1e8 _ZN11CBtListenerD2Ev=0x0913a20c _ZN18CTelephonyListenerC2Ev=0x091c9e0c _ZN18CTelephonyListenerD2Ev=0x091c9e30 _ZN14CPhoneListenerC2Ev=0x091b780c _ZN14CPhoneListenerD2Ev=0x091b7830 _ZN14CSoundListenerC2Ev=0x091ae614 _ZN14CSoundListenerD2Ev=0x091ae638 _ZN18CAttributeListenerC2Ev=0x0915eda8 _ZN18CAttributeListenerD2Ev=0x0915edcc _ZN17CCarServiceClientC2Ev=0x09162c38 _ZN17CCarServiceClientD2Ev=0x09162c5c _ZN14CKombiListenerC2Ev=0x0915884c _ZN14CKombiListenerD2Ev=0x09158870 _ZN23CPersistencySysListenerC2Ev=0x09030e4c _ZN23CPersistencySysListenerD2Ev=0x09030e70 _ZN16CPackageListenerD2Ev=0x088d77b0 _ZN12CTimerClientC2Ev=0x0808581c _ZN12CTimerClientD2Ev=0x080857fc _ZN12CHddListenerC2Ev=0x0852ce94 _ZN12CHddListenerD2Ev=0x0852ceb8 _ZN15CPlayerListenerC2Ev=0x0918bbe0 _ZN15CPlayerListenerD2Ev=0x0918bc04 _ZN9COnOffFSMC1EP11COnOffOwner=0x088e48f4 _ZN9COnOffFSMD1Ev=0x088e47b0 _ZN8CHBTimerC1EP12CTimerClient=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN5CTimeC1Eii=0x08c7c560 _ZN5CTimeD1Ev=0x08c7c572 _ZN7CUptimeC1ERK5CTimeii=0x0876cfdc _ZN7CUptimeC1Ev=0x0876cf9c _ZN7CUptimeD1Ev=0x0876cffc _ZN10SClockDateC1Ev=0x091549ca _ZN10SClockDateD1Ev=0x09154a28 _ZN10SClockTimeC1Ev=0x09154a74 _ZN10SClockTimeD1Ev=0x09154ae8 _ZN11CSystemInfoC1Ev=0x088e6d20 _ZN11CSystemInfoD1Ev=0x088e6adc */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiCtor __asm__("d_09d01e00");
extern const char sMOSTSubSystem[] __asm__("s_096a8674");
extern const char sNavigationApplication[] __asm__("s_096a8684");
extern const char sOnOffDevCtrlName[] __asm__("s_096a869c");
extern const char sDSIPresCtrl[] __asm__("s_096a86ac");
extern const char sPersistencePresCtrl[] __asm__("s_096a86b8");
extern const char sPersistencySysCtrl[] __asm__("s_096a86cc");
extern const char sKeyPanelDevCtrl[] __asm__("s_096a86e0");
extern const char sBluetoothPresCtrl[] __asm__("s_096a86f0");
extern const char sTelephonyPresCtrl[] __asm__("s_096a8704");
extern const char sAudioManagementPresCtrl[] __asm__("s_096a8718");
extern const char sCarParkingSystemPresCtrl[] __asm__("s_096a8730");
extern const char sCarServicePresCtrl[] __asm__("s_096a874c");
extern const char sCarKombiPresCtrl[] __asm__("s_096a8760");
extern const char sHddMgrInt[] __asm__("s_096a8774");
extern const char sDomainHandlerFailed[] __asm__("s_096a8780");
extern const char sStartingDsi[] __asm__("s_096a87a8");

extern COnOffPresCtrl *gOnOffPresCtrl __asm__("d_09a502d4");

COnOffDevCtrl *getOnOffDevCtrl(const char *name) __asm__("FUN_0876b654");
CDSIPresCtrl *getDsiPresCtrl(const char *name) __asm__("FUN_09089ac8");
CPersistenceBroker *getPersistenceBroker(const char *name) __asm__("FUN_0871951c");
SPersistencyAdmin *getPersistencySys(const char *name) __asm__("FUN_09030404");
CClientRegistry *getClientRegistry(const char *name) __asm__("FUN_0852954c");
CKeyPanel *getKeyPanel(const char *name) __asm__("FUN_0870814c");
SBtShutdown *getBluetooth(const char *name) __asm__("FUN_09139758");
CTelephony *getTelephony(const char *name) __asm__("FUN_091c9884");
CPhone *getPhone(const char *name) __asm__("FUN_091b7230");
CSound *getSound(const char *name) __asm__("FUN_091ace38");
CAttributeNotifier *getParkingSystem(const char *name) __asm__("FUN_0915e23c");
CCarService *getCarService(const char *name) __asm__("FUN_0916228c");
CKombi *getKombi(const char *name) __asm__("FUN_09157918");
CHdd *getHddMgr(const char *name) __asm__("FUN_0852bc30");
int currentTime() __asm__("FUN_088e6a20");
CDomainHandler *getDomainHandler(COnOffPresCtrl *owner) __asm__("FUN_088dedf0");
void startDsi(CDSIPresCtrl *dsi, int a) __asm__("FUN_09089b8c");
void addKeyPanelListener(CKeyPanel *k, unsigned id, CKeyPanelListener *l) __asm__("FUN_087081d8");

void removeKeyPanelListener(CKeyPanel *k, CKeyPanelListener *l) __asm__("FUN_08708200");
void detachCarService(CCarService *s, CCarServiceClient *c) __asm__("FUN_09162388");
void detachKombi(CKombi *k, CKombiListener *l) __asm__("FUN_091579cc");
void detachSound(CSound *s, CSoundListener *l) __asm__("FUN_091aceec");
void detachPersistence(CPersistenceBroker *b, CPersistenceClient *c) __asm__("FUN_08719618");
void detachDevCtrl(COnOffDevCtrl *d, CDevCtrlListener *l) __asm__("FUN_0876b750");
void removeClient(CClientRegistry *r, const CHBString &name) __asm__("FUN_085296cc");
void detachHdd(CHdd *h, CHddListener *l) __asm__("FUN_0852bd58");
void detachPlayer(CPlayer *p, CPlayerListener *l) __asm__("FUN_0918b638");
void releaseCarService(CCarService *s) __asm__("FUN_09162300");
void releaseParkingSystem(CAttributeNotifier *n) __asm__("FUN_0915e268");
void releaseKombi(CKombi *k) __asm__("FUN_0915795c");
void releaseBluetooth(SBtShutdown *b) __asm__("FUN_091397cc");
void releaseTelephony(CTelephony *t) __asm__("FUN_091c98b0");
void releasePhone(CPhone *p) __asm__("FUN_091b72a4");
void releaseSound(CSound *s) __asm__("FUN_091ace7c");
void releaseKeyPanel(CKeyPanel *k) __asm__("FUN_08708190");
void releasePersistencySys(SPersistencyAdmin *a) __asm__("FUN_09030460");
void releaseClientRegistry(CClientRegistry *r) __asm__("FUN_085295c0");
void releasePersistenceBroker(CPersistenceBroker *b) __asm__("FUN_08719590");
void releaseDsiPresCtrl(CDSIPresCtrl *d) __asm__("FUN_09089af4");
void releaseOnOffDevCtrl(COnOffDevCtrl *d) __asm__("FUN_0876b6c8");
void releaseHddMgr(CHdd *h) __asm__("FUN_0852bcd0");
void releasePlayer(CPlayer *p) __asm__("FUN_0918b5dc");
void releaseTimeService(CTimeService *t) __asm__("FUN_090503fc");

COnOffPresCtrl::COnOffPresCtrl()
    : COnOffProxy(sMOSTSubSystem),
      CNaviSubSystem(sNavigationApplication),
      devCtrl(getOnOffDevCtrl(sOnOffDevCtrlName)),
      dsi(getDsiPresCtrl(sDSIPresCtrl)),
      broker(getPersistenceBroker(sPersistencePresCtrl)),
      persistencyAdmin(getPersistencySys(sPersistencySysCtrl)),
      clients(getClientRegistry(sPersistencySysCtrl)),
      keyPanel(getKeyPanel(sKeyPanelDevCtrl)),
      btShutdown(getBluetooth(sBluetoothPresCtrl)),
      telephony(getTelephony(sTelephonyPresCtrl)),
      phone(getPhone(sTelephonyPresCtrl)),
      sound(getSound(sAudioManagementPresCtrl)),
      notifier(getParkingSystem(sCarParkingSystemPresCtrl)),
      carService(getCarService(sCarServicePresCtrl)),
      kombi(getKombi(sCarKombiPresCtrl)),
      timeService(0),
      hdd(getHddMgr(sHddMgrInt)),
      player(0),
      fsm(this),
      breakdownTimer(this),
      breakdownTimeout(50000),
      startupTimer(this),
      startupTimeout(30000),
      currentUptime(CTime(0, 0), currentTime(), 0),
      networkMode(1),
      pendingPersistence(0),
      m_1992(0),
      m_1994(0),
      iocBoloMode(0),
      hwSample(0xff),
      hwVariant(0xff),
      domainHandler(0),
      memIfsState(0),
      parkHddState(0),
      startEjectState(0),
      stopEjectState(0),
      networkPending(0),
      networkUp(0),
      networkReady(0),
      pad9(0),
      breakdown(0),
      carServiceRequested(0),
      ircDeviceId(0),
      ircFunctionId(0),
      racDeviceId(0),
      hddLastState(-1),
      hddReady(0),
      hddResetDone(0),
      btPresent(0),
      btShutdownDone(0),
      validTime(0),
      validDate(0)
{
    CHBTrace t(&tiCtor);
    domainHandler = getDomainHandler(this);
    gOnOffPresCtrl = this;
    if (!domainHandler) {
        COnOffPresCtrl *self = this;
        if (self)
            t.error(sDomainHandlerFailed);
    }
    t.info(sStartingDsi);
    startDsi(dsi, 0);
    CKeyPanelListener *l = this;
    addKeyPanelListener(keyPanel, 0xc0000000, l);
    addKeyPanelListener(keyPanel, 0xc0000001, l);
}

COnOffPresCtrl::~COnOffPresCtrl()
{
    removeKeyPanelListener(keyPanel, this);
    detachCarService(carService, this);
    detachKombi(kombi, this);
    detachSound(sound, this);
    detachPersistence(broker, this);
    detachDevCtrl(devCtrl, this);
    removeClient(clients, CHBString(sOnOffPresCtrl));
    detachHdd(hdd, this);
    if (player) {
        COnOffPresCtrl *self = this;
        detachPlayer(player, self);
    }
    releaseCarService(carService);
    releaseParkingSystem(notifier);
    releaseKombi(kombi);
    releaseBluetooth(btShutdown);
    releaseTelephony(telephony);
    releasePhone(phone);
    releaseSound(sound);
    releaseKeyPanel(keyPanel);
    releasePersistencySys(persistencyAdmin);
    releaseClientRegistry(clients);
    releasePersistenceBroker(broker);
    releaseDsiPresCtrl(dsi);
    releaseOnOffDevCtrl(devCtrl);
    releaseHddMgr(hdd);
    if (player)
        releasePlayer(player);
    if (timeService)
        releaseTimeService(timeService);
    gOnOffPresCtrl = 0;
}
