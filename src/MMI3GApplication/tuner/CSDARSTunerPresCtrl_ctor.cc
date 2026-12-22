/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CSDARSTunerPresCtrlBaseD2Ev=0x080753b4 _ZN18CSPHSDARSTunerStubD2Ev=0x091a1ce0 _ZN29CSPHSDARSTunerEngineeringStubD2Ev=0x091a2dbc _ZN20CSGPersistencyClientD2Ev=0x08527160 _ZN14CTimerListenerD2Ev=0x080857fc _ZN19CFBlockInfoListenerD2Ev=0x080b43a4 _ZN24CAudioManagementListenerD2Ev=0x08391aa4 _ZN20CPersistencyListenerD2Ev=0x08529e04 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN12CPositionSetD1Ev=0x088bbba8 _ZN15CSDARSRadioTextD1Ev=0x0871ba14 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN23CSDARSTunerPresCtrlBaseC2Ev=0x08075388 _ZN18CSPHSDARSTunerStubC2Ev=0x091a1d60 _ZN29CSPHSDARSTunerEngineeringStubC2Ev=0x091a2dec _ZN20CSGPersistencyClientC2Ev=0x08527134 _ZN14CTimerListenerC2Ev=0x0808581c _ZN19CFBlockInfoListenerC2Ev=0x080b44a4 _ZN24CAudioManagementListenerC2Ev=0x08391a80 _ZN20CPersistencyListenerC2Ev=0x08529de0 _ZN8CHBTimerC1EP14CTimerListener=0x08094968 _ZN12CPositionSetC1Ei=0x088bbb5c _ZN15CSDARSRadioTextC1Ev=0x0907a9a8 _ZN15CSDARSSelectionC1Ev=0x089560a4 _ZN21CSDARSStoredSelectionC1Ev=0x089560bc _ZN17CSDARSFrequenciesC1Ev=0x0907addc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSDARSTunerPresCtrlC1Ev=0x08959e7c _ZN19CSDARSTunerPresCtrlD1Ev=0x08958aac _ZN19CSDARSTunerPresCtrlD0Ev=0x08958728 _ZTV19CSDARSTunerPresCtrl=0x096e7460 _ZdlPv=0x0807e414 */
#include "CSDARSTunerPresCtrl.h"

extern const char *audioRoleName __asm__("d_09a5042c");
extern const char *persistencyRoleName __asm__("d_09a50428");
extern const CHBTraceInfo traceConstructor __asm__("d_09d05174");

static inline CFBlockInfoListener *fblockListenerOf(CSDARSTunerPresCtrl *self)
{
    return self;
}

CSDARSTunerPresCtrl::~CSDARSTunerPresCtrl()
{
    m_tuner->serviceProvider()->removeListener(this);
    m_tuner->electronicCode()->removeListener(this);
    m_tuner->categoryList()->removeListener(this);
    m_tuner->signalQuality()->removeListener(this);
    m_tuner->stationList()->removeListener(this);
    m_tuner->currentStationInfo()->removeListener(this);
    m_tuner->radioText()->removeListener(this);
    m_tuner->electronicCodeDataModule()->removeListener(this);
    m_tuner->selectStation()->removeListener(this);
    m_tuner->subscriptionStatus()->removeListener(this);
    m_tuner->operatingMode()->removeListener(this);
    m_tuner->toneFrequencies()->removeListener(this);
    m_tuner->bitErrorRate()->removeListener(this);
    m_tuner->debugCommand()->removeListener(this);
    m_tuner->removeListener(fblockListenerOf(this));
    m_audioManagement->removeListener(0xc0000005, this);
    m_audioManagement->removeListener(0x80000000, this);
    CAudioManagementProxy::releaseProxy(audioRoleName);
    m_persistency->unregisterClient(m_persistencyKey);
    CPersistencyProxy::releaseProxy(persistencyRoleName);
}

CSDARSTunerPresCtrl::CSDARSTunerPresCtrl()
    : m_tuner(CSDARSTunerFBlock::create(1, this, 0)),
      m_audioManagement(CAudioManagementProxy::getProxy(audioRoleName)),
      m_persistency(CPersistencyProxy::getProxy(persistencyRoleName)),
      m_persistencyKey(CHBComponent::getCurrent().getName()),
      m_deviceConnected(0),
      m_audioAvailable(0),
      m_audioPending(0),
      m_versionSystem(-1),
      m_selectStationStatus(0),
      m_operatingModeStatus(0),
      m_debugStatus(0),
      m_selectStationTimer(this),
      m_operatingModeTimer(this),
      m_debugTimer(this),
      m_stationListTimer(this),
      m_categoryListTimer(this),
      m_stationPositions(255),
      m_categoryPositions(255),
      m_notificationTimer(this),
      m_notificationTime(0),
      m_persistencyLoaded(0),
      m_notificationTimeValid(0),
      m_stationListReceived(0),
      m_categoryListReceived(0),
      m_updateTimer(this),
      m_updateCount(-1),
      m_updateTotal(200),
      m_selectionPending(0),
      m_updateId(0),
      m_radioTextTimer(this)
{
    CHBTrace trace(&traceConstructor);
    CSPHSDARSTunerStub::updateDeviceState(1);
    m_tuner->serviceProvider()->addListener(this);
    m_tuner->electronicCode()->addListener(this);
    m_tuner->categoryList()->addListener(this);
    m_tuner->signalQuality()->addListener(this);
    m_tuner->stationList()->addListener(this);
    m_tuner->currentStationInfo()->addListener(this);
    m_tuner->radioText()->addListener(this);
    m_tuner->electronicCodeDataModule()->addListener(this);
    m_tuner->selectStation()->addListener(this);
    m_tuner->subscriptionStatus()->addListener(this);
    m_tuner->operatingMode()->addListener(this);
    m_tuner->toneFrequencies()->addListener(this);
    m_tuner->bitErrorRate()->addListener(this);
    m_tuner->debugCommand()->addListener(this);
    m_audioManagement->addListener(0xc0000005, this);
    m_audioManagement->addListener(0x80000000, this);
    m_persistency->registerClient(m_persistencyKey);
    clearRadioTexts();
}
