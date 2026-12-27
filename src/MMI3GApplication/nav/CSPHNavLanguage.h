#ifndef CSPHNAVLANGUAGE_H
#define CSPHNAVLANGUAGE_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBTimer.h"
#include "CNavStringList.h"

struct CLanguageCode {
    unsigned char m_first;
    unsigned char m_second;
    unsigned short m_country;
};

class CSpeakerIdList {
public:
    unsigned char &at(int index) __asm__("FUN_08584e74");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[4];
};

class CNavSpeaker {
public:
    CNavSpeaker();
    ~CNavSpeaker();
    CNavSpeaker &operator=(const CNavSpeaker &other) __asm__("FUN_08101cf8");

    CLanguageCode m_code;
    int m_4;
    CSpeakerIdList m_ids;
    int m_28;
};

class CNavSpeakerList {
public:
    CNavSpeakerList &operator=(const CNavSpeakerList &other) __asm__("FUN_08101e50");

    CNavSpeaker &at(int index) __asm__("FUN_08585058");
    const CNavSpeaker &at(int index) const __asm__("FUN_08584d20");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[10];
};

class CSpeakerDevice {
public:
    void setSpeaker(const int &group, const int &type, unsigned char id) __asm__("FUN_08106014");
};

class CLanguagePresenter {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void setAvailableTTSLanguages(const CNavStringList &languages);
    virtual void setCurrentLanguage(const CHBString &language);
    virtual void vfe8();
    virtual void vfec();
    virtual void vff0();
    virtual void vff4();
    virtual void vff8();
    virtual void vffc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16c();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void stopGuidance();
    virtual void restartGuidance();

private:
    char m_4[2324];

public:
    CSpeakerDevice *m_device;
};

class CNavigationDevice {
public:
    int setProperty(int group, int id, const CHBString &value) __asm__("FUN_08584824");

private:
    int m_0[11];
};

class CSPHNavLanguage {
public:
    void responseSetLanguage(const int &result) __asm__("FUN_08584994");
    void requestAFA_TriggerVoiceOutputExFailed(int result) __asm__("FUN_08584a64");
    void requestSetLanguageFailed(int result) __asm__("FUN_08584b84");
    CHBString languageName(const CLanguageCode &code) __asm__("FUN_08584c10");
    void setNLGLanguage() __asm__("FUN_08584c80");
    CHBString getBestMatchingTTSLanguage(const CLanguageCode &code) __asm__("FUN_08584eac");
    int isTTSLanguageAvailable(const CHBString &language) __asm__("FUN_08584fd4");
    CHBString getTTSLanguageFromSpeakerId(int id) __asm__("FUN_08585090");
    CNavSpeaker getBestMatchingNavSpeaker(const CHBString &language) __asm__("FUN_08585188");
    int getSpeakerIdFromTTSLanguage(const CHBString &language) __asm__("FUN_085852c0");
    int setTTSLanguage(const CHBString &language) __asm__("FUN_085848ac");
    void checkLanguages() __asm__("FUN_08585388");
    void setAvailableTTSLanguages(const CNavStringList &languages) __asm__("FUN_0858595c");
    void setLanguage(const CHBString &language) __asm__("FUN_08585a58");
    void onLanguageUpdate(const CHBString &language, const int &status) __asm__("FUN_08585b78");
    void setSpeaking(int isSpeaking) __asm__("FUN_08585b40");
    void setGuidanceActive(int isActive) __asm__("FUN_08585b5c");
    void setCurrentSpeaker(unsigned char id) __asm__("FUN_085858f0");
    void processEvent(const CNavTimerEvent &event) __asm__("FUN_08585c08");
    void setAvailableNavLanguages(const CNavSpeakerList &languages) __asm__("FUN_08585cd0");

private:
    char m_0[28];
    CNavigationDevice m_device;
    CLanguagePresenter *m_presenter;
    CNavSpeakerList m_speakers;
    CHBString m_language;
    CHBString m_requestedLanguage;
    CHBString m_ttsLanguage;
    CNavStringList m_ttsLanguages;
    int m_isLanguagePending;
    unsigned char m_speakerId;
    CHBTimer m_retryTimer;
    int m_isGuidanceStopped;
    int m_isSpeaking;
    int m_isGuidanceActive;
    int m_isReportPending;
    int m_isVoiceOutputFailed;
};

#endif
