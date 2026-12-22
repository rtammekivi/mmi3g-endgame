/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN16CHBComponentBaseC2Ev=0x08075388 _ZN16CHBComponentBaseD2Ev=0x080753b4 _ZN16CSPHDABTunerStubC2Ev=0x09168790 _ZN16CSPHDABTunerStubD2Ev=0x091686a8 _ZN27CSPHDABTunerEngineeringStubC2Ev=0x0916d084 _ZN27CSPHDABTunerEngineeringStubD2Ev=0x0916cfa8 _ZN12CPersistenceC2Ev=0x08527134 _ZN12CPersistenceD2Ev=0x08527160 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN18CDABDeviceListenerC2Ev=0x080b44a4 _ZN18CDABDeviceListenerD2Ev=0x080b43a4 _ZN24CAudioManagementListenerC2Ev=0x08391a80 _ZN24CAudioManagementListenerD2Ev=0x08391aa4 _ZN25CPersistencyAdminListenerC2Ev=0x08529de0 _ZN25CPersistencyAdminListenerD2Ev=0x08529e04 _ZN24CDABTunerIPCheckListenerC2Ev=0x088b2018 _ZN24CDABTunerIPCheckListenerD2Ev=0x088b19e4 _ZN18CDABServiceRequestC1Ev=0x088addf4 _ZN15CDABTuneRequestC1Ev=0x088adf24 _ZN13CDABFlagArrayC1Ej=0x088bbb5c _ZN13CDABFlagArrayD1Ev=0x088bbba8 _ZN12CDABEnsembleC1Ev=0x0907605c _ZN12CDABEnsembleD1Ev=0x088adbfc _ZN8CDABListI11CDABServiceEC1Ei=0x088b2088 _ZN8CDABListI11CDABServiceED1Ev=0x088af6ec _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN16CSPHDABTunerStub20updateDetectedDeviceERKi=0x091697b4 _ZN16CSPHDABTunerStub21updateDRCSwitchStatusEi=0x091699cc _ZN27CSPHDABTunerEngineeringStub25updateFrequencyListActiveEi=0x0916e200 _ZN27CSPHDABTunerEngineeringStub20updateLinkingFeatureEi=0x0916e0a8 _ZN27CSPHDABTunerEngineeringStub27updateEnforcedLinkingSourceERKi=0x0916e068 _ZN27CSPHDABTunerEngineeringStub14updateSettingsEt=0x0916de08 _ZN17CDABTunerPresCtrlC1Ev=0x088b45d4 _ZN17CDABTunerPresCtrlD1Ev=0x088b1d90 _ZN17CDABTunerPresCtrlD0Ev=0x088b1a80 _ZTV17CDABTunerPresCtrl=0x096940dc _ZdlPv=0x0807e414 */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo traceConstructor __asm__("d_09d0094c");

extern const char *audioRoleName __asm__("d_09a50264");
extern const char *persistencyRoleName __asm__("d_09a50260");
int hbCancelThread(unsigned short id) __asm__("FUN_080836a4");

CDABTunerPresCtrl::CDABTunerPresCtrl()
    : m_device(CDABDevice::create(1, this, 0)),
      m_followingMaster(CFollowingMasterDevice::create(0, this, 0)),
      m_audioManagement(CAudioManagementProxy::getProxy(audioRoleName)),
      m_persistencyAdmin(CPersistencyAdminProxy::getProxy(persistencyRoleName)),
      m_persistencyName(CHBComponent::getCurrent().getName()),
      m_deviceType(DAB_DEVICE_NONE),
      m_deviceAvailable(0),
      m_followingMasterAvailable(0),
      m_audioAvailable(0),
      m_seekRequest(SEEKSERVICEMODE_UNDEFINED),
      m_seekMode(SEEKSERVICEMODE_UNDEFINED),
      m_linkingMode(LINKINGMODE_UNDEFINED),
      m_linkingUsage(0),
      m_selectState(METHOD_IDLE),
      m_seekState(METHOD_IDLE),
      m_tuneState(METHOD_IDLE),
      m_selectDataState(METHOD_IDLE),
      m_selectHandle(0xffff),
      m_seekHandle(0xffff),
      m_tuneHandle(0xffff),
      m_selectDataHandle(0xffff),
      m_selectTimer(this),
      m_seekTimer(this),
      m_tuneTimer(this),
      m_selectDataTimer(this),
      m_delayResponseTimer(this),
      m_delayResponse(0),
      m_ensembleListTimer(this),
      m_serviceListTimer(this),
      m_componentListTimer(this),
      m_userAppListTimer(this),
      m_frequencyListTimer(this),
      m_motTimer(this),
      m_listUpdateTimer(this),
      m_listNotificationTimer(this),
      m_notificationTime(0),
      m_ensembleFlags(255),
      m_serviceFlags(255),
      m_componentFlags(255),
      m_userAppFlags(255),
      m_frequencyFlags(20),
      m_ipCheckThread(0x7fff),
      m_ipAvailable(0),
      m_persistencyRead(0),
      m_notificationTimeRead(0),
      m_ensembleListReceived(0),
      m_serviceListReceived(0),
      m_componentListReceived(0),
      m_dataServiceListReceived(0),
      m_userAppListReceived(0),
      m_1672(0),
      m_ensembleId(0),
      m_ecc(0),
      m_sid(0),
      m_scidi(0),
      m_sync(0),
      m_lastEnsembleId(0),
      m_lastEcc(0),
      m_lastSid(0),
      m_testMode(TESTMODE_UNDEFINED),
      m_1704(0),
      m_frequencyListActive(0),
      m_linkingFeature(1),
      m_enforcedLinkingSource(0),
      m_settings(0x1502),
      m_quality(0),
      m_fmActive(0),
      m_ensembleTag(0),
      m_serviceTag(0),
      m_componentTag(0),
      m_storedServices(10)
{
    CHBTrace trace(&traceConstructor);
    m_audioManagement->addListener(0xc0000005, this);
    CSPHDABTunerStub::updateDetectedDevice(m_deviceType);
    CSPHDABTunerStub::updateDRCSwitchStatus(0);
    CSPHDABTunerEngineeringStub::updateFrequencyListActive(m_frequencyListActive);
    CSPHDABTunerEngineeringStub::updateLinkingFeature(m_linkingFeature);
    CSPHDABTunerEngineeringStub::updateEnforcedLinkingSource(m_enforcedLinkingSource);
    CSPHDABTunerEngineeringStub::update76(m_1704);
    CSPHDABTunerEngineeringStub::updateSettings(m_settings);
    if (!tunerVariant) {
        CSPHDABTunerEngineeringStub::updateAnnouncementStatus(ANNOUNCEMENT_NONE);
        CSPHDABTunerEngineeringStub::updateAnnouncementFilter(0);
    }
    m_persistencyAdmin->addListener(CHBString(m_persistencyName));
}

CDABTunerPresCtrl::~CDABTunerPresCtrl()
{
    removeListeners();
    CDABTunerPresCtrl *owner = this;
    m_device->removeListener(this);
    m_followingMaster->removeListener(owner);
    m_audioManagement->removeListener(0xc0000005, this);
    CAudioManagementProxy::releaseProxy(audioRoleName);
    m_persistencyAdmin->removeListener(CHBString(m_persistencyName));
    CPersistencyAdminProxy::releaseProxy(persistencyRoleName);
    if (m_ipCheckThread != 0x7fff)
        hbCancelThread(m_ipCheckThread);
}
