/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CTIMRecordTimerC1Ev=0x0907c4b8 */

#include "CTIMTunerPresCtrlImpl.h"

extern const CHBTraceInfo d_09d07b58 __asm__("d_09d07b58");
extern const char s_0970eb6c[] __asm__("s_0970eb6c");
extern const CHBTraceInfo d_09d07bb8 __asm__("d_09d07bb8");
extern const char s_0970e454[] __asm__("s_0970e454");
extern const CHBTraceInfo d_09d07b94 __asm__("d_09d07b94");
extern const char s_0970eaa4[] __asm__("s_0970eaa4");
extern const CHBTraceInfo d_09d07ba0 __asm__("d_09d07ba0");
extern const char s_0970ebec[] __asm__("s_0970ebec");
extern const char s_0970ec08[] __asm__("s_0970ec08");
extern const char s_0970ec2c[] __asm__("s_0970ec2c");
extern const char s_0970ec5c[] __asm__("s_0970ec5c");
extern const CHBTraceInfo d_09d07c3c __asm__("d_09d07c3c");
extern const char s_0970ec88[] __asm__("s_0970ec88");
extern const char s_0970ecac[] __asm__("s_0970ecac");
extern const CHBTraceInfo d_09d07c30 __asm__("d_09d07c30");
extern const char s_0970ecd4[] __asm__("s_0970ecd4");
extern const CHBTraceInfo d_09d07c24 __asm__("d_09d07c24");
extern const char s_0970ebbc[] __asm__("s_0970ebbc");

static inline const char *playbackModeName(int mode)
{
    return mode == PLAYBACK_STOP            ? s_stop
           : mode == PLAYBACK_PLAY          ? s_play
           : mode == PLAYBACK_PAUSE         ? s_pause
           : mode == PLAYBACK_FAST_FORWARD  ? s_fastForward
           : mode == PLAYBACK_FAST_BACKWARD ? s_fastBackward
                                            : s_undefined;
}

void CTIMTunerPresCtrl::printMessageList()
{
    CHBTrace trace(&d_09d07b58);
    const CTIMMessageList &messages = CSPHTIMTunerStub::getMessageList();
    for (int i = 0; i < messages.count(); i++) {
        const CTIMMessage &message = messages[i];
        if (trace.isEnabled(64))
            trace.debug(s_0970eb6c, message.getId(), message.getLengthSeconds(), message.getLengthMinutes(), message.getHour(),
                        message.getMinute(), message.getDay(), message.getMonth(), message.getYear(), message.getPi(),
                        message.getStation().c_str());
    }
}

int CTIMTunerPresCtrl::hasMessage(const unsigned char &id)
{
    const CTIMMessageList &messages = CSPHTIMTunerStub::getMessageList();
    for (int i = 0; i < messages.count(); i++) {
        if (messages[i].getId() == id)
            return 1;
    }
    return 0;
}

int CTIMTunerPresCtrl::hasRecordTimer(const unsigned char &id)
{
    const CTIMRecordTimerList &timers = CSPHTIMTunerStub::getTimers();
    for (int i = 0; i < timers.count(); i++) {
        if (timers[i].getId() == id)
            return 1;
    }
    return 0;
}

void CTIMTunerPresCtrl::processResultTIMPlayback(int error)
{
    CHBTrace trace(&d_09d07bb8);
    m_playbackPending = 0;
    m_playbackTimer.stop();
    if (!error) {
        responsePlayback(PLAYBACK_OK);
    } else {
        trace.warning(s_0970e454);
        responsePlayback(PLAYBACK_FAILED);
    }
    if (m_nextMode)
        requestPlayback(m_nextMode, m_nextMessage);
}

void CTIMTunerPresCtrl::pauseMessage()
{
    CHBTrace trace(&d_09d07b94);
    int isPlaying = m_status == TIM_PLAY || m_status == TIM_FAST_FORWARD;
    if (isPlaying || m_status == TIM_FAST_BACKWARD) {
        m_nextMessage = 0xff;
        if (m_playbackPending) {
            m_nextMode = PLAYBACK_PAUSE;
        } else {
            m_nextMode = PLAYBACK_NONE;
            sendPlayback(PLAYBACK_PAUSE, 0xff);
        }
    } else {
        trace.warning(s_0970eaa4);
        responsePlayback(PLAYBACK_FAILED);
    }
}

void CTIMTunerPresCtrl::playMessage(unsigned char id)
{
    CHBTrace trace(&d_09d07ba0);
    trace.info(s_0970ebec, m_status != TIM_RECORD ? notCapitalText : emptyText);
    if (trace.isEnabled(64))
        trace.debug(s_0970ec08, id, hasMessage(id) == 1 ? emptyText : notCapitalText);
    if (m_status != TIM_RECORD && hasMessage(id) == 1) {
        if (m_playbackPending) {
            m_nextMessage = id;
            m_nextMode = PLAYBACK_PLAY;
        } else {
            if ((m_status != TIM_STOP && m_currentMessage != id) || (m_status == TIM_PLAY && m_currentMessage == id)) {
                trace.info(s_0970ec2c);
                stopMessage();
                m_nextMessage = id;
                m_nextMode = PLAYBACK_PLAY;
            } else {
                m_nextMessage = 0xff;
                m_nextMode = PLAYBACK_NONE;
                sendPlayback(PLAYBACK_PLAY, id);
            }
            m_currentMessage = id;
        }
    } else {
        trace.warning(s_0970ec5c);
        responsePlayback(PLAYBACK_FAILED);
    }
}

void CTIMTunerPresCtrl::requestPlayback(const TIMPlaybackMode &mode, const unsigned char &id)
{
    CHBTrace trace(&d_09d07c3c);
    trace.info(s_0970ec88, playbackModeName(mode), id);
    if (!m_deviceConnected) {
        trace.warning(s_0970ecac);
        responsePlayback(PLAYBACK_NO_DEVICE);
    } else {
        switch (mode) {
        case PLAYBACK_STOP:
            stopMessage();
            break;
        case PLAYBACK_PLAY:
            playMessage(id);
            break;
        case PLAYBACK_PAUSE:
            pauseMessage();
            break;
        case PLAYBACK_FAST_FORWARD:
            fastForwardMessage();
            break;
        case PLAYBACK_FAST_BACKWARD:
            fastBackwardMessage();
            break;
        }
    }
}

void CTIMTunerPresCtrl::requestSetTimer(const CTIMRecordTimer &timer)
{
    CHBTrace trace(&d_09d07c30);
    if (m_settingsReceived == 1 && (unsigned char)m_device->getRecordingSettings().m_numberOfTimers.get()
        && m_device->isConnected() == 1 && hasRecordTimer((unsigned char)timer.getId()) == 1) {
        if (trace.isEnabled(64))
            trace.debug(s_0970ecd4, timer.getId(), !timer.getActive() ? notText : emptyText, timer.getMinute(), timer.getHour());
        CTIMRecordTimerAttribute &attribute = m_device->getRecordTimer();
        attribute.setHour(timer.getId(), timer.getHour());
        attribute.setMinute(timer.getId(), timer.getMinute());
        attribute.setActive(timer.getId(), !timer.getActive() ? 2 : 1);
        attribute.send(2, timer.getId(), -1);
    } else {
        CTIMRecordTimer pending = timer;
        m_pendingTimer = &pending;
    }
}

void CTIMTunerPresCtrl::requestTriggerDebugCommand(const int &command, const int &param1, const int &param2)
{
    CHBTrace trace(&d_09d07c24);
    trace.info(s_0970ebbc, command, param1, param2);
    switch (command) {
    case 0:
        printDebugHelp();
        break;
    case 1:
        sendRecordCommand(1);
        break;
    case 2:
        sendRecordCommand(2);
        break;
    case 3:
        sendRecordCommand(3);
        break;
    case 4:
        sendRecordCommand(10);
        break;
    case 5:
        sendRecordCommand(11);
        break;
    case 10:
        requestPlayback((TIMPlaybackMode)param1, (unsigned char)param2);
        break;
    case 11:
        requestPlayback(PLAYBACK_STOP, invalidMessageId);
        break;
    case 12: {
        CTIMRecordTimer timer;
        timer.m_id = param1 >> 8;
        timer.m_hour = param2;
        timer.m_minute = param2 >> 8;
        timer.m_active = (param1 & 0xff) != 0;
        requestSetTimer(timer);
        break;
    }
    case 20:
        printMessageList();
        break;
    case 100:
        requestRecordAfterShutdown(1);
        break;
    case 200:
        requestRecordAfterShutdown(2);
        break;
    }
}

void CTIMTunerPresCtrl::requestRecordAfterShutdown(const int &mode)
{
    if (!m_settingsReceived) {
        m_pendingRecordAfterShutdown = mode;
    } else if (mode) {
        CTIMRecordTimer timer;
        unsigned char count = m_settings.m_numberOfTimers;
        for (unsigned char i = 0; i < count; i++) {
            timer.setId(i);
            timer.setHour(0);
            timer.setMinute(0);
            timer.setActive(0);
            requestSetTimer(timer);
        }
        if (mode == 2) {
            m_device->getLogging().setLevel(3);
            m_device->getLogging().sendAll(0);
        }
    }
}
