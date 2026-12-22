#ifndef CGNAVDEVLANGSM_H
#define CGNAVDEVLANGSM_H

#pragma interface

#include "CGNavDevStateMachines.h"

class CGNavDevLANGSM : public CGNavDevMachine {
public:
    enum State {
        STATE_DISCONNECTED,
        STATE_IDLE,
        STATE_LOADING_AVAILABLE_LANGUAGES,
        STATE_LOADING_AVAILABLE_SPEAKERS,
        STATE_OPERABLE,
        STATE_LOADING_SPEAKER,
        STATE_LOADING_LANGUAGE
    };
    enum LoadStatus {
        LOAD_STARTED = 1,
        LOAD_FINISHED,
        LOAD_FAILED
    };
    enum SpeakerType {
        SPEAKER_DEFAULT,
        SPEAKER_MALE,
        SPEAKER_FEMALE,
        SPEAKER_BY_ID
    };

    explicit CGNavDevLANGSM(CGNavDevCtrl *controller);
    CGNavDevLANGSM(const CHBString &name, CGNavDevCtrl *controller);
    virtual void onConnected();
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d79244");
    virtual CHBString stateText() const;
    virtual ~CGNavDevLANGSM();
    virtual void reset();
    virtual void onDisconnected();
    virtual void loadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId) __asm__("FUN_08d78814");
    virtual const char *stateName() const __asm__("FUN_08d78d0c");
    virtual int loadPending() __asm__("FUN_08d78954");
    virtual int findSpeaker(const CGNavDevLanguageCode &code, int speakerType, unsigned char speakerId) __asm__("FUN_08d78f78");
    virtual void retry() __asm__("FUN_08d78b20");
    virtual void connect() __asm__("FUN_08d79cdc");

protected:
    CGNavDevLanguageCode m_code;
    int m_language;
    unsigned char m_speakerId;
    int m_speakerType;
    CGNavDevLanguageCode m_loadingCode;
    int m_loadingLanguage;
    unsigned char m_loadingSpeakerId;
    int m_loadingSpeakerType;
    CGNavDevLanguageCode m_pendingCode;
    int m_pendingLanguage;
    unsigned char m_pendingSpeakerId;
    int m_pendingSpeakerType;
    unsigned char m_requestedSpeaker;
    int m_loadProgress;
    CGNavDevSpeakers m_speakers;
    int m_speakerIndex;
    int m_isLoadStarted;
    int m_retries;
};

class CGNavDevLANGDBSM : public CGNavDevLANGSM {
public:
    explicit CGNavDevLANGDBSM(CGNavDevCtrl *controller);
    virtual void onConnected();
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d77df8");
    virtual CHBString stateText() const __asm__("FUN_08d773a4");
    virtual ~CGNavDevLANGDBSM();
    virtual void reset();
    virtual void onDisconnected();
    virtual void loadLanguage(const int &language, const int &speakerType, const unsigned char &speakerId) __asm__("FUN_08d77450");
    virtual int loadPending() __asm__("FUN_08d778b4");
    virtual void retry() __asm__("FUN_08d77590");
    virtual void connect() __asm__("FUN_08d785d4");
    virtual int findSpeakerId(CGNavDevLanguageCode code, unsigned char &speakerId) __asm__("FUN_08d777b0");
    virtual int findLanguage(CGNavDevLanguageCode code, int &language) __asm__("FUN_08d776fc");

private:
    int m_isWaitingForLanguage;
};

extern CGNavDevLanguageCode navDevLanguageCodes[] __asm__("d_09d0f528");

#endif
