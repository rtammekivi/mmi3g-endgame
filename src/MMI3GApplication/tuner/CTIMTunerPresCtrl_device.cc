/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CTIMTunerPresCtrlImpl.h"

extern const CHBTraceInfo d_09d07c0c __asm__("d_09d07c0c");
extern const CHBTraceInfo d_09d07c18 __asm__("d_09d07c18");
extern const CHBTraceInfo d_09d07b64 __asm__("d_09d07b64");
extern const char s_0970eb08[] __asm__("s_0970eb08");
extern const CHBTraceInfo d_09d07c48 __asm__("d_09d07c48");
extern const char s_0970e9e8[] __asm__("s_0970e9e8");
extern const CHBTraceInfo d_09d07c54 __asm__("d_09d07c54");
extern const char s_0970e980[] __asm__("s_0970e980");
extern const CHBTraceInfo d_09d07c60 __asm__("d_09d07c60");
extern const char s_0970ee58[] __asm__("s_0970ee58");
extern const char s_0970ee74[] __asm__("s_0970ee74");
extern const char s_0970ee94[] __asm__("s_0970ee94");
extern const char s_0970eea4[] __asm__("s_0970eea4");
extern const char s_0970eebc[] __asm__("s_0970eebc");
extern const char s_0970eed4[] __asm__("s_0970eed4");
extern const char s_0970eeec[] __asm__("s_0970eeec");
extern const char s_0970ef08[] __asm__("s_0970ef08");
extern const char s_0970ef1c[] __asm__("s_0970ef1c");

void CTIMTunerPresCtrl::processDeviceDisconnected()
{
    CHBTrace trace(&d_09d07c0c);
    m_deviceConnected = 0;
    m_audioAvailable = 0;
    m_dateTimePending = 1;
    m_statusTimer.stop();
    m_recordState = RECORD_UNDEFINED;
    m_device->getStatus().disableNotification();
    m_device->getMessageList().disableNotification();
    m_device->getMemoUsage().disableNotification();
    m_device->getRecordingSettings().disableNotification();
    if (m_messageFrequencyActive == 1)
        m_device->getMessageFrequencyList().disableNotification();
    m_device->getStatus().reset();
    m_device->getMessageList().reset();
    m_device->getPlayback().reset();
    m_device->getDateTime().reset();
    m_device->getRecordTimer().reset();
    m_device->getMemoUsage().reset();
    m_device->getRecordingSettings().reset();
    m_device->getMessageFrequencyList().reset();
    updateDeviceState(DEVICE_DISCONNECTED);
}

void CTIMTunerPresCtrl::requestMessageFrequencyActive(const int &active)
{
    int value = active;
    if (m_messageFrequencyActive != value) {
        m_messageFrequencyActive = value;
        if (m_deviceConnected == 1) {
            if (value == 0)
                m_device->getMessageFrequencyList().disableNotification();
            else
                m_device->getMessageFrequencyList().enableNotification();
        }
        updateMessageFrequencyActive(m_messageFrequencyActive);
    }
}

void CTIMTunerPresCtrl::processDeviceConnected()
{
    CHBTrace trace(&d_09d07c18);
    m_deviceConnected = 1;
    m_device->getStatus().enableNotification();
    m_device->getMessageList().enableNotification();
    m_device->getMemoUsage().enableNotification();
    m_device->getRecordingSettings().enableNotification();
    if (m_messageFrequencyActive == 1)
        m_device->getMessageFrequencyList().enableNotification();
    registerAudioSources();
}

void CTIMTunerPresCtrl::registerAudioSources()
{
    CHBTrace trace(&d_09d07b64);
    if (m_audioManagement) {
        int validity = m_audioManagement->getAvailableValidity();
        int available = m_audioManagement->getAvailable();
        if (validity == 2)
            m_audioAvailable = available;
        trace.info(s_0970eb08, !m_audioAvailable ? notText : emptyText,
                   !m_deviceConnected ? notText : emptyText);
        if (m_audioAvailable == 1 && m_deviceConnected == 1) {
            m_audioManagement->registerSource(5, m_device->getFBlockId(), m_device->getInstanceId(), 1);
            updateDeviceState(DEVICE_AVAILABLE);
        } else if (m_deviceConnected == 1) {
            updateDeviceState(DEVICE_NO_AUDIO);
        } else {
            updateDeviceState(DEVICE_DISCONNECTED);
        }
    }
}

void CTIMTunerPresCtrl::processCSPHCarKombiNotificationEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d07c48);
    switch (event.m_id) {
    case 0xc0000002:
    case 0xc0000003:
        updateDateTime();
        break;
    default:
        trace.warning(s_0970e9e8, event.m_id);
        break;
    }
}

void CTIMTunerPresCtrl::processTimerEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d07c54);
    if (isTimerEvent(event.m_reason, m_playbackTimer)) {
        m_playbackTimer.stop();
        processResultTIMPlayback(1);
    } else if (isTimerEvent(event.m_reason, m_statusTimer)) {
        trace.warning(s_0970e980);
        updateStatus();
    }
}

void CTIMTunerPresCtrl::processStatus(const CHBNotificationEvent &event)
{
    switch (event.m_functionId) {
    case 0x200:
        processStatusTIMStatus();
        break;
    case 0x201:
        processStatusTIMMessageList();
        break;
    case 0x400:
        processStatusTIMRecordTimer();
        break;
    case 0x401:
        processStatusTIMMemoUsage();
        break;
    case 0x402:
        processStatusTIMMessageFrequencyList();
        break;
    case 0x404:
        processStatusTIMRecordingSettings();
        break;
    }
}

void CTIMTunerPresCtrl::processLogDevInfoEvent(const CHBNotificationEvent &event)
{
    CHBTrace trace(&d_09d07c60);
    const char *text = 0;
    switch (event.m_reason) {
    case 11:
        processDeviceConnected();
        break;
    case 12:
        processDeviceDisconnected();
        break;
    case 7:
        if (event.m_functionId == 0x202) {
            processResultTIMPlayback(0);
        } else {
            text = s_0970ee58;
        }
        break;
    case 1:
        processStatus(event);
        break;
    case 6:
        if (event.m_functionId == 0x202) {
            processProcessingTIMPlayback();
        } else {
            text = s_0970ee74;
        }
        break;
    case 4:
        text = s_0970ee94;
        break;
    case 14:
        text = s_0970eea4;
        break;
    case 10:
        text = s_0970eebc;
        break;
    case 8:
        text = s_0970eed4;
        break;
    case 9:
        text = s_0970eeec;
        break;
    default:
        text = s_0970ef08;
        break;
    }
    if (text)
        trace.warning(s_0970ef1c, text, event.m_functionId);
}
