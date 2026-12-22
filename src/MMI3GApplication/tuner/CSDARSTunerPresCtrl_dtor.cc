/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CSDARSTunerPresCtrlBaseD2Ev=0x080753b4 _ZN18CSPHSDARSTunerStubD2Ev=0x091a1ce0 _ZN29CSPHSDARSTunerEngineeringStubD2Ev=0x091a2dbc _ZN20CSGPersistencyClientD2Ev=0x08527160 _ZN14CTimerListenerD2Ev=0x080857fc _ZN19CFBlockInfoListenerD2Ev=0x080b43a4 _ZN24CAudioManagementListenerD2Ev=0x08391aa4 _ZN20CPersistencyListenerD2Ev=0x08529e04 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN12CPositionSetD1Ev=0x088bbba8 _ZN15CSDARSRadioTextD1Ev=0x0871ba14 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN19CSDARSTunerPresCtrlD1Ev=0x08958aac _ZN19CSDARSTunerPresCtrlD0Ev=0x08958728 _ZTV19CSDARSTunerPresCtrl=0x096e7460 _ZdlPv=0x0807e414 */
#include "CSDARSTunerPresCtrl.h"

extern const char *audioRoleName __asm__("d_09a5042c");
extern const char *persistencyRoleName __asm__("d_09a50428");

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
