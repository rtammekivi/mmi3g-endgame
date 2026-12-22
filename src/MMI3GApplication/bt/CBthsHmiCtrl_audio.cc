/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CBthsHmiCtrlClass.h"

extern const char msgBusy[] __asm__("s_0965a654");
extern int audioOwner __asm__("d_09a3baa8");
extern unsigned char bthsInstances __asm__("d_09a3baac");

extern const CHBTraceInfo traceOnRespAudio __asm__("d_09cfcb60");
extern const char msgOnRespAudio[] __asm__("s_09659e74");
extern const char msgUnsolicited[] __asm__("s_09659e94");

void CBthsHmiCtrl::onRespAudio(int result)
{
    CHBTrace trace(&traceOnRespAudio);
    trace.info(msgOnRespAudio, m_access.bthsId());
    if (m_request.m_audioRequest > 0) {
        m_request.m_audioRequest = 0;
        if (result == 1 && audioOwner)
            responseSwitchAudio(1);
        else
            responseSwitchAudio(0);
    } else {
        trace.info(msgUnsolicited);
    }
}

class CHBMutex {
public:
    int lock(int timeout) __asm__("FUN_080804bc");
    void unlock() __asm__("FUN_08080678");

    int m_0;
};

extern CHBMutex audioMutex __asm__("d_09cfca38");
extern const CHBTraceInfo traceRequestSwitchAudio __asm__("d_09cfcf08");
extern const char msgRequestSwitchAudio[] __asm__("s_09659d1c");
extern const char msgSwitchAudioOn[] __asm__("s_09659d48");
extern const char msgAudioAlreadyOn[] __asm__("s_09659d6c");
extern const char msgCannotSwitchOn[] __asm__("s_09659d8c");
extern const char msgSwitchAudioOff[] __asm__("s_09659dcc");
extern const char msgAudioAlreadyOff[] __asm__("s_09659df0");
extern const char msgCannotSwitchOff[] __asm__("s_09659e10");
extern const char msgMultipleRequest[] __asm__("s_09659e54");

void CBthsHmiCtrl::requestSwitchAudio(const int &on)
{
    CHBTrace trace(&traceRequestSwitchAudio);
    trace.info(msgRequestSwitchAudio, m_access.bthsId(), on);
    if (m_request.m_audioRequest == 0) {
        audioMutex.lock(-1);
        if (on == 1) {
            if (audioOwner == 0) {
                audioOwner = m_access.bthsId();
                if (m_access.api())
                    m_access.api()->eventSwitchAudio(1, 0);
                m_request.m_audioRequest = 1;
                trace.info(msgSwitchAudioOn);
            } else if (audioOwner == m_access.bthsId()) {
                responseSwitchAudio(1);
                trace.info(msgAudioAlreadyOn);
            } else {
                responseSwitchAudio(0);
                trace.info(msgCannotSwitchOn);
            }
        } else {
            if (audioOwner == m_access.bthsId()) {
                audioOwner = 0;
                if (m_access.api())
                    m_access.api()->eventSwitchAudio(0, 0);
                m_request.m_audioRequest = 1;
                trace.info(msgSwitchAudioOff);
            } else if (audioOwner == 0) {
                responseSwitchAudio(0);
                trace.info(msgAudioAlreadyOff);
            } else {
                responseSwitchAudio(0);
                trace.info(msgCannotSwitchOff);
            }
        }
        audioMutex.unlock();
    } else {
        trace.info(msgMultipleRequest);
        responseSwitchAudio(0);
    }
}

extern const CHBTraceInfo traceOnMicMuteOnOff __asm__("d_09cfcc44");
extern const char msgOnMicMuteOnOff[] __asm__("s_0965ad2c");
extern const char msgMicMuteWrongState[] __asm__("s_0965ad54");
extern const char msgMicMuteNotValid[] __asm__("s_0965ad8c");
extern const char msgMicMuteAlreadySet[] __asm__("s_0965adc0");

int CBthsHmiCtrl::onMicMuteOnOff(int mute, int userData)
{
    CHBTrace trace(&traceOnMicMuteOnOff);
    trace.info(msgOnMicMuteOnOff, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respMicMuteOnOff(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    int micMute;
    switch (mute) {
    case 0:
        micMute = 0;
        break;
    case 1:
        micMute = 1;
        break;
    default:
        if (m_access.api())
            m_access.api()->respMicMuteOnOff(4, m_request.m_userData);
        m_request.m_userData = 0;
        trace.info(msgMicMuteWrongState);
        return 0;
    }
    if (m_stub.data().micMuteState() != 2) {
        if (m_access.api())
            m_access.api()->respMicMuteOnOff(5, m_request.m_userData);
        m_request.m_userData = 0;
        trace.info(msgMicMuteNotValid);
        return 0;
    }
    if (m_stub.data().micMute() == micMute) {
        if (m_access.api())
            m_access.api()->respMicMuteOnOff(1, m_request.m_userData);
        m_request.m_userData = 0;
        trace.info(msgMicMuteAlreadySet);
        return 1;
    }
    m_request.m_state = 9;
    m_request.m_timer->start(10000, 1);
    m_stub.setMicMute(micMute);
    return 1;
}

extern const CHBTraceInfo traceOnHandsFreeOnOff __asm__("d_09cfce9c");
extern const char msgOnHandsFreeOnOff[] __asm__("s_0965aae4");
extern const char msgModeOn[] __asm__("s_0965ab0c");
extern const char msgBths1Off[] __asm__("s_0965ab44");
extern const char msgBths2Off[] __asm__("s_0965ab8c");
extern const char msgBths1OffOther[] __asm__("s_0965abd4");
extern const char msgBths2OffOther[] __asm__("s_0965ac24");
extern const char msgOnlyOneBths[] __asm__("s_0965ac74");
extern const char msgParameterError[] __asm__("s_0965ac8c");
extern const char msgHandsFreeNotValid[] __asm__("s_0965accc");
extern const char msgHandsFreeOk[] __asm__("s_0965ad00");

int CBthsHmiCtrl::onHandsFreeOnOff(int mode, int userData)
{
    CHBTrace trace(&traceOnHandsFreeOnOff);
    trace.info(msgOnHandsFreeOnOff, m_access.bthsId());
    if (m_request.m_userData) {
        if (m_access.api())
            m_access.api()->respHandsFreeOnOff(5, userData);
        trace.info(msgBusy);
        return 0;
    }
    m_request.m_userData = userData;
    int telMode;
    switch (mode) {
    case 0:
        telMode = 0;
        trace.info(msgModeOn);
        break;
    case 1:
        if (m_access.bthsId() == 1) {
            telMode = 1;
            trace.info(msgBths1Off);
        } else {
            telMode = 2;
            trace.info(msgBths2Off);
        }
        break;
    case 2:
        if (bthsInstances == 3) {
            if (m_access.bthsId() == 1) {
                telMode = 2;
                trace.info(msgBths1OffOther);
            } else {
                telMode = 1;
                trace.info(msgBths2OffOther);
            }
        } else {
            if (m_access.api())
                m_access.api()->respHandsFreeOnOff(3, userData);
            m_request.m_userData = 0;
            trace.warning(msgOnlyOneBths);
            return 1;
        }
        break;
    default:
        if (m_access.api())
            m_access.api()->respHandsFreeOnOff(4, m_request.m_userData);
        m_request.m_userData = 0;
        trace.info(msgParameterError);
        return 0;
    }
    if (m_stub.data().handsFreeState() != 2) {
        if (m_access.api())
            m_access.api()->respHandsFreeOnOff(14, m_request.m_userData);
        m_request.m_userData = 0;
        trace.info(msgHandsFreeNotValid);
        return 1;
    }
    if (m_stub.data().handsFree() == telMode) {
        if (m_access.api())
            m_access.api()->respHandsFreeOnOff(1, m_request.m_userData);
        m_request.m_userData = 0;
        trace.info(msgHandsFreeOk);
        return 1;
    }
    m_request.m_state = 8;
    m_request.m_timer->start(10000, 1);
    m_stub.setHandsFree(telMode);
    return 1;
}
