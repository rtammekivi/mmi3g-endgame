#ifndef CGNAVDEVAFASM_H
#define CGNAVDEVAFASM_H

#pragma interface

#include "CGNavDevStateMachines.h"

class CGNavDevAudioClient {
public:
    virtual void slot0();
    virtual ~CGNavDevAudioClient();
    virtual void connect(int deviceId, unsigned char instance);
};

class CGNavDevAFASM : public CGNavDevMachine {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_INIT,
        STATE_IDLE,
        STATE_REQUESTED_TO_AUDIO,
        STATE_ACCEPTED_FROM_AUDIO,
        STATE_DENIED_FROM_AUDIO,
        STATE_REQUESTING_ANNOUNCEMENT,
        STATE_ABORTING_ANNOUNCEMENT,
        STATE_REPEATING_ANNOUNCEMENT,
        STATE_MUTING_ANNOUNCEMENTS
    };

    explicit CGNavDevAFASM(CGNavDevCtrl *controller);
    virtual void onConnected() __asm__("FUN_08d7a8c8");
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d7a958");
    virtual CHBString stateText() const __asm__("FUN_08d7a818");
    virtual ~CGNavDevAFASM();
    virtual void start(int isApproved) __asm__("FUN_08d7a2c4");
    virtual void abort() __asm__("FUN_08d7a390");
    virtual void repeat() __asm__("FUN_08d7a46c");
    virtual void triggerVoiceOutput(const CHBString &announcement, const unsigned short &priority) __asm__("FUN_08d7a5e8");
    virtual void triggerVoiceOutput(const unsigned short &requestHandle, const unsigned short &command, const CHBString &utterance) __asm__("FUN_08d7a6b4");
    virtual void mute(int isOn) __asm__("FUN_08d7a514");
    virtual void acknowledgeAudioChannel(int isApproved);
    virtual int isMuted() const;
    virtual int isSpeaking() const;
    virtual void setMuted(int isMuted);
    virtual void setSpeaking(int isSpeaking);
    virtual const char *stateName() const __asm__("FUN_08d7ad44");
    virtual void initialize();

private:
    int m_20;
    int m_isMuted;
    int m_isSpeaking;
    CGNavDevAudioClient *m_client;
    int m_isVoiceOutputTriggered;
};

#endif
