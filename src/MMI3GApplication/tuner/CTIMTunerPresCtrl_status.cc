/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CTIMRecordTimerC1Ev=0x0907c4b8 _ZN21CTIMRecordingSettingsC1Ev=0x0907c508 */

#include "CTIMTunerPresCtrlImpl.h"

extern const CHBTraceInfo d_09d07b70 __asm__("d_09d07b70");
extern const char s_0970e84c[] __asm__("s_0970e84c");
extern const CHBTraceInfo d_09d07c00 __asm__("d_09d07c00");
extern const char s_0970e880[] __asm__("s_0970e880");
extern const char s_0970e8a8[] __asm__("s_0970e8a8");
extern const char s_0970e8c4[] __asm__("s_0970e8c4");
extern const char s_0970e8f0[] __asm__("s_0970e8f0");
extern const char s_0970e92c[] __asm__("s_0970e92c");
extern const char s_0970e954[] __asm__("s_0970e954");
extern const CHBTraceInfo d_09d07bdc __asm__("d_09d07bdc");
extern const char s_0970e9ac[] __asm__("s_0970e9ac");
extern const CHBTraceInfo d_09d07be8 __asm__("d_09d07be8");
extern const char s_0970edc8[] __asm__("s_0970edc8");
extern const char s_0970edc4[] __asm__("s_0970edc4");
extern const CHBTraceInfo d_09d07bc4 __asm__("d_09d07bc4");
extern const char s_0970edf0[] __asm__("s_0970edf0");
extern const char s_0970ede8[] __asm__("s_0970ede8");
extern const char s_0970edec[] __asm__("s_0970edec");

void CTIMTunerPresCtrl::updateStatus()
{
    CHBTrace trace(&d_09d07b70);
    CSPHTIMTunerStub *stub = this;
    CTIMTimeStatus &timeStatus = stub->getTimeStatus();
    m_statusTimer.stop();
    m_recordState = RECORD_UNDEFINED;
    timeStatus.m_status = m_status;
    timeStatus.m_timePosition = m_device->getStatus().m_timePosition.get();
    stub->notify(0xc0000001);
    if (trace.isEnabled(64)) {
        unsigned short position = timeStatus.m_timePosition;
        trace.debug(s_0970e84c, statusName(m_status), position);
    }
}

void CTIMTunerPresCtrl::processStatusTIMStatus()
{
    CHBTrace trace(&d_09d07c00);
    switch (m_device->getStatus().m_status.get()) {
    case 1:
        m_status = TIM_STOP;
        break;
    case 2:
        m_status = TIM_PLAY;
        break;
    case 3:
        m_status = TIM_PAUSE;
        break;
    case 4:
        m_status = TIM_FAST_FORWARD;
        break;
    case 5:
        m_status = TIM_FAST_BACKWARD;
        break;
    case 6:
        m_status = TIM_RECORD;
        break;
    default:
        m_status = TIM_UNDEFINED;
        break;
    }
    if (m_recordPending == 1 && m_status == TIM_STOP) {
        m_recordPending = 0;
        sendRecordCommand(3);
    }
    switch (m_recordState) {
    case RECORD_UNDEFINED:
        trace.info(s_0970e880);
        updateStatus();
        if (m_status == TIM_RECORD) {
            trace.info(s_0970e8a8);
            m_recordState = RECORD_RECORDING;
        }
        break;
    case RECORD_RECORDING:
        if (m_status == TIM_STOP) {
            trace.info(s_0970e8c4);
            m_statusTimer.start(500, 1);
            m_recordState = RECORD_WAIT_FOR_MESSAGE_LIST;
        } else if (m_status != TIM_RECORD) {
            trace.warning(s_0970e8f0);
            updateStatus();
        }
        break;
    case RECORD_WAIT_FOR_MESSAGE_LIST:
        trace.info(s_0970e92c);
        break;
    case RECORD_WAIT_FOR_STATUS:
        trace.info(s_0970e954);
        updateStatus();
        break;
    }
}

void CTIMTunerPresCtrl::processStatusTIMMemoUsage()
{
    CHBTrace trace(&d_09d07bdc);
    CTIMMemoUsage &usage = CSPHTIMTunerStub::getMemoUsage();
    usage.setMemory(m_device->getMemoUsage().m_memory.get());
    usage.setFreeMessages(m_device->getMemoUsage().m_freeMessages.get());
    if (trace.isEnabled(64))
        trace.debug(s_0970e9ac, usage.getMemory(), usage.getFreeMessages());
    CSPHTIMTunerStub::notify(0xc0000003);
}

void CTIMTunerPresCtrl::processStatusTIMRecordTimer()
{
    CHBTrace trace(&d_09d07be8);
    if (!m_settingsReceived) {
        m_recordTimerPending = 1;
        return;
    }
    CTIMRecordTimer timer;
    CSPHTIMTunerStub *stub = this;
    CTIMRecordTimerList &timers = stub->getTimers();
    CTIMRecordTimerAttribute &attribute = m_device->getRecordTimer();
    timers.clear();
    unsigned count = stub->getRecordingSettings().m_numberOfTimers;
    for (unsigned char i = 0; i < count; i++) {
        timer.setId(i);
        timer.setHour(attribute.getHour(i));
        timer.setMinute(attribute.getMinute(i));
        timer.setActive(attribute.getActive(i) == 1);
        if (trace.isEnabled(64))
            trace.debug(s_0970edc8, timer.getId(), timer.getHour(), timer.getMinute(), !timer.getActive() ? s_0970edc4 : emptyText);
        timers.add(timer);
    }
    stub->notify(0xc0000002);
}

void CTIMTunerPresCtrl::processStatusTIMRecordingSettings()
{
    CHBTrace trace(&d_09d07bc4);
    CTIMRecordingSettings settings;
    settings.m_numberOfTimers = m_device->getRecordingSettings().m_numberOfTimers.get();
    settings.m_recordAfterShutdown = m_device->getRecordingSettings().m_recordAfterShutdown.get();
    updateRecordingSettings(settings);
    m_settingsReceived = 1;
    m_device->getRecordTimer().send(1, -1, -1);
    if (trace.isEnabled(64))
        trace.debug(s_0970edf0, settings.m_numberOfTimers, settings.m_recordAfterShutdown == 1 ? s_0970ede8 : s_0970edec);
    if (m_pendingRecordAfterShutdown) {
        requestRecordAfterShutdown(m_pendingRecordAfterShutdown);
        m_pendingRecordAfterShutdown = 0;
    }
    if (m_pendingTimer) {
        requestSetTimer(*m_pendingTimer);
        m_pendingTimer = 0;
    }
    if (m_recordTimerPending == 1) {
        processStatusTIMRecordTimer();
        m_recordTimerPending = 0;
    }
}
