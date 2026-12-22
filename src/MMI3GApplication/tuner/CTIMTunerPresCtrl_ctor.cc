/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN16CHBComponentBaseC2Ev=0x08075388 _ZN16CHBComponentBaseD2Ev=0x080753b4 _ZN16CSPHTIMTunerStubC2Ev=0x091b8268 _ZN16CSPHTIMTunerStubD2Ev=0x091b8208 _ZN27CSPHTIMTunerEngineeringStubC2Ev=0x091ba5d0 _ZN27CSPHTIMTunerEngineeringStubD2Ev=0x091ba5a0 _ZN18CTIMDeviceListenerC2Ev=0x080b44a4 _ZN18CTIMDeviceListenerD2Ev=0x080b43a4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN24CAudioManagementListenerC2Ev=0x08391a80 _ZN24CAudioManagementListenerD2Ev=0x08391aa4 _ZN17CCarKombiListenerC2Ev=0x0915884c _ZN17CCarKombiListenerD2Ev=0x09158870 _ZN16CSPHTIMTunerStub17updateDeviceStateERK14TIMDeviceState=0x091b8808 _ZN27CSPHTIMTunerEngineeringStub28updateMessageFrequencyActiveEi=0x091ba7dc _ZN17CTIMTunerPresCtrlC1Ev=0x089a59dc _ZN17CTIMTunerPresCtrlD1Ev=0x089a4e80 _ZN17CTIMTunerPresCtrlD0Ev=0x089a4c40 _ZTV17CTIMTunerPresCtrl=0x0970e324 _ZdlPv=0x0807e414 */

#include "CTIMTunerPresCtrlImpl.h"

extern const CHBTraceInfo d_09d07c6c __asm__("d_09d07c6c");
extern const char s_0970ed28[] __asm__("s_0970ed28");
extern const char *audioRoleName __asm__("d_09a50468");
extern const char *carKombiRoleName __asm__("d_09a50464");

static inline CTIMDeviceListener *deviceListenerOf(CTIMTunerPresCtrl *self)
{
    return self;
}

CTIMTunerPresCtrl::~CTIMTunerPresCtrl()
{
    m_pendingTimer = 0;
    m_playbackTimer.stop();
    m_statusTimer.stop();
    m_device->getStatus().removeListener(this);
    m_device->getMessageList().removeListener(this);
    m_device->getPlayback().removeListener(this);
    m_device->getRecordTimer().removeListener(this);
    m_device->getMemoUsage().removeListener(this);
    m_device->getRecordingSettings().removeListener(this);
    m_device->getMessageFrequencyList().removeListener(this);
    m_device->removeListener(deviceListenerOf(this));
    if (m_audioManagement) {
        m_audioManagement->removeListener(0xc0000005, this);
        CAudioManagementProxy::releaseProxy(audioRoleName);
    }
    if (m_carKombi) {
        m_carKombi->removeListener(this);
        CCarKombiProxy::releaseProxy(carKombiRoleName);
    }
}

CTIMTunerPresCtrl::CTIMTunerPresCtrl()
    : m_device(CTIMDevice::create(0, this, 0)),
      m_audioManagement(CAudioManagementProxy::getProxy(audioRoleName)),
      m_carKombi(CCarKombiProxy::getProxy(carKombiRoleName)),
      m_deviceConnected(0),
      m_audioAvailable(0),
      m_dateTimePending(1),
      m_recordPending(0),
      m_messageFrequencyActive(0),
      m_settingsReceived(0),
      m_recordTimerPending(0),
      m_second(0),
      m_minute(0),
      m_hour(0),
      m_day(0),
      m_month(0),
      m_year(0),
      m_status(0),
      m_playbackPending(0),
      m_playbackTimer(this),
      m_currentMessage(0xff),
      m_nextMode(PLAYBACK_NONE),
      m_nextMessage(0xff),
      m_statusTimer(this),
      m_recordState(0),
      m_pendingRecordAfterShutdown(0),
      m_pendingTimer(0)
{
    CHBTrace trace(&d_09d07c6c);
    m_device->getStatus().addListener(this);
    m_device->getMessageList().addListener(this);
    m_device->getPlayback().addListener(this);
    m_device->getRecordTimer().addListener(this);
    m_device->getMemoUsage().addListener(this);
    m_device->getRecordingSettings().addListener(this);
    m_device->getMessageFrequencyList().addListener(this);
    if (m_audioManagement)
        m_audioManagement->addListener(0xc0000005, this);
    else
        trace.error(s_0970ed28, audioRoleName);
    if (m_carKombi) {
        m_carKombi->addListener(0xc0000002, this);
        m_carKombi->addListener(0xc0000003, this);
    } else {
        trace.error(s_0970ed28, carKombiRoleName);
    }
    CSPHTIMTunerStub::updateDeviceState(DEVICE_DISCONNECTED);
    CSPHTIMTunerEngineeringStub::updateMessageFrequencyActive(m_messageFrequencyActive);
}
