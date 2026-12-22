/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/tuner */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN18CGAMFMTunerDevCtrlC1ERK17CGAMFMTunerConfig=0x083496a0 _ZTV18CGAMFMTunerDevCtrl=0x0948f244 _ZN12CTunerObjectC2Ev=0x08075388 _ZN12CTunerObjectD2Ev=0x080753b4 _ZN16CMostEventClientC2Ev=0x080b44a4 _ZN16CMostEventClientD2Ev=0x080b43a4 _ZN19CTunerAudioListenerC2Ev=0x08391a80 _ZN19CTunerAudioListenerD2Ev=0x08391aa4 _ZN20CTunerPresetListenerC2Ev=0x083484dc _ZN20CTunerPresetListenerD2Ev=0x083484bc _ZN17CGAMFMTunerConfigC1ERKS_=0x0834c7b0 _ZN17CGAMFMTunerConfigD1Ev=0x0834bd34 _ZN16CTunerPropertiesC1EP18CGAMFMTunerDevCtrl=0x08363f74 _ZN16CTunerPropertiesD1Ev=0x08363fbc _ZN18CTunerRequestQueueC1EP18CGAMFMTunerDevCtrl=0x083639b4 _ZN18CTunerRequestQueueD1Ev=0x083639f0 _ZN15CTunerCallbacksC1EP18CGAMFMTunerDevCtrl=0x083636f8 _ZN15CTunerCallbacksD1Ev=0x08363728 _ZN21CTunerEngineeringDataC1EP18CGAMFMTunerDevCtrl=0x08363400 _ZN21CTunerEngineeringDataD1Ev=0x08363430 _ZN18CTunerInstanceListC1Ev=0x08085636 _ZN18CTunerInstanceListD1Ev=0x0808588c _ZN15CTunerTriedListC1Ev=0x0810f770 _ZN15CTunerTriedListD1Ev=0x08111b6c _ZN24CTunerInformationHandlerC1EP18CGAMFMTunerDevCtrlP16CTunerPropertiesP15CTunerLogDevice=0x0835ecbc _ZN24CTunerInformationHandlerD1Ev=0x0835ed20 _ZN18CTunerPTY31HandlerC1EP18CGAMFMTunerDevCtrlP16CTunerPropertiesP15CTunerLogDevice=0x0835d460 _ZN18CTunerPTY31HandlerD1Ev=0x0835d42c _ZN15CTunerTAHandlerC1EP18CGAMFMTunerDevCtrlP16CTunerPropertiesP15CTunerLogDevice=0x0835dae8 _ZN15CTunerTAHandlerD1Ev=0x0835dab4 _ZN19CTunerSwitchHandlerC1EP18CGAMFMTunerDevCtrlP16CTunerPropertiesP15CTunerCallbacksP15CTunerLogDevice=0x0835e1f4 _ZN19CTunerSwitchHandlerD1Ev=0x0835e24c _ZN20CTunerStationHandlerC1EP18CGAMFMTunerDevCtrlP16CTunerPropertiesP15CTunerCallbacksP15CTunerLogDevice=0x08360160 _ZN20CTunerStationHandlerD1Ev=0x083601b8 _ZN22CTunerExclusiveHandlerC1EP18CGAMFMTunerDevCtrlP16CTunerPropertiesP15CTunerLogDevice=0x08361c60 _ZN22CTunerExclusiveHandlerD1Ev=0x08361cc0 _ZN24CTunerEngineeringHandlerC1EP18CGAMFMTunerDevCtrlP18CTunerRequestQueueP21CTunerEngineeringDataP15CTunerLogDevice=0x0835a9e0 _ZN24CTunerEngineeringHandlerD1Ev=0x0835aa40 _ZN20CTunerRequestHandlerC1EP18CGAMFMTunerDevCtrl=0x083592f4 _ZN20CTunerRequestHandlerD1Ev=0x08359334 _ZN15CTunerMasterFSMC1EP24CTunerInformationHandler=0x08357ea8 _ZN15CTunerMasterFSMD1Ev=0x08357ee0 _ZN21CTunerAnnouncementFSMC1EPv=0x08356214 _ZN21CTunerAnnouncementFSMD1Ev=0x08356244 _ZN15CTunerSwitchFSMC1EP19CTunerSwitchHandler=0x08354c6c _ZN15CTunerSwitchFSMD1Ev=0x08354c98 _ZN20CTunerInformationFSMC1EP20CTunerStationHandler=0x08356f30 _ZN20CTunerInformationFSMD1Ev=0x08356f5c _ZN18CTunerExclusiveFSMC1EP22CTunerExclusiveHandler=0x08351dc4 _ZN18CTunerExclusiveFSMD1Ev=0x08351d24 _ZN20CTunerEngineeringFSMC1EP24CTunerEngineeringHandler=0x0834dcbc _ZN20CTunerEngineeringFSMD1Ev=0x0834dc44 _ZN16CTunerRequestFSMC1EP20CTunerRequestHandler=0x0834cc30 _ZN16CTunerRequestFSMD1Ev=0x0834cc00 _ZN17STunerSessionListC1Ev=0x08349064 _ZN17STunerSessionListD1Ev=0x0834904c _ZN13CTunerSinkMapC1Ev=0x08349688 _ZN13CTunerSinkMapD1Ev=0x083490d0 _ZN13STunerStationC1Ev=0x08445f9c _ZN13STunerStationD1Ev=0x08445fcc _ZN18CGAMFMTunerDevCtrlD1Ev=0x083493c0 _ZN18CGAMFMTunerDevCtrlD0Ev=0x0834910c */
#include "CGAMFMTunerDevCtrl.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CTunerLogDevice *createTunerLogDevice(unsigned char instance, CMostEventClient *listener, int type) __asm__("FUN_08348670");
void *tunerLogDeviceEvents(CTunerLogDevice *device) __asm__("FUN_084ec614");
void addTunerLogDeviceListener(void *events, CMostEventClient *listener) __asm__("FUN_08c6dc20");

extern const CHBTraceInfo traceRegister __asm__("d_09cd8e40");
extern const char fileNameDevCtrl[] __asm__("s_0948f2b4");
extern const char nameAudioManagement[] __asm__("s_0948f2e8");

CGAMFMTunerDevCtrl::CGAMFMTunerDevCtrl(const CGAMFMTunerConfig &config)
    : m_config(config), m_properties(this), m_queue(this), m_callbacks(this), m_engineeringData(this),
      m_device(createTunerLogDevice(config.m_instanceId, this, 0)),
      m_audioManagement(CTunerAudioManagement::getProxy(nameAudioManagement)),
      m_informationHandler(this, &m_properties, m_device), m_pty31Handler(this, &m_properties, m_device),
      m_taHandler(this, &m_properties, m_device), m_switchHandler(this, &m_properties, &m_callbacks, m_device),
      m_stationHandler(this, &m_properties, &m_callbacks, m_device), m_exclusiveHandler(this, &m_properties, m_device),
      m_engineeringHandler(this, &m_queue, &m_engineeringData, m_device), m_requestHandler(this),
      m_masterFSM(&m_informationHandler), m_pty31FSM(&m_pty31Handler), m_taFSM(&m_taHandler),
      m_switchFSM(&m_switchHandler), m_informationFSM(&m_stationHandler), m_exclusiveFSM(&m_exclusiveHandler),
      m_engineeringFSM(&m_engineeringHandler), m_requestFSM(&m_requestHandler), m_pendingRequests(&m_queue.getPending()),
      m_region(&m_properties.getRegion()), m_profileState(0), m_waveband(-1), m_stationsUpdateFM(0), m_stationsUpdateAM(0)
{
    CHBTrace trace(&traceRegister);
    if (!m_device)
        hbAssertFailed(119, fileNameDevCtrl);
    initializeNotifications();
    initializeProfileParts();
    initializeStateMachines();
    registerAudio();
    if (m_config.isBlockNameQueried()) {
        CTunerDeviceManager *manager = CTunerDeviceManager::getInstance();
        manager->addListener(tunerDeviceType(), this);
        addTunerLogDeviceListener(tunerLogDeviceEvents(m_device), this);
    } else {
        registerFunctions();
    }
}

static inline void stopBlockNameQuery(const CGAMFMTunerConfig &config, CMostEventClient *listener)
{
    if (!config.isBlockNameQueried())
        return;
    CTunerDeviceManager *manager = CTunerDeviceManager::getInstance();
    manager->removeListener(tunerDeviceType(), listener);
}

CGAMFMTunerDevCtrl::~CGAMFMTunerDevCtrl()
{
    stopBlockNameQuery(m_config, this);
    unregisterFunctions();
    unregisterAudio();
    disconnect();
}
