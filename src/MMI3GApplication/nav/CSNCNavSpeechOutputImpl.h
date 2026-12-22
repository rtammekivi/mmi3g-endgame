#ifndef CSNCNAVSPEECHOUTPUTIMPL_H
#define CSNCNAVSPEECHOUTPUTIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"

#pragma interface

class CNavSpeechLanguage {
public:
    CNavSpeechLanguage();
    virtual ~CNavSpeechLanguage();
    CNavSpeechLanguage &operator=(const CNavSpeechLanguage &other)
    {
        m_language = other.m_language;
        m_region = other.m_region;
        m_variant = other.m_variant;
        return *this;
    }
    void get(unsigned char &language, unsigned char &region, unsigned short &variant) const __asm__("FUN_08e3c038");
    void set(unsigned char language, unsigned char region, unsigned short variant) __asm__("FUN_08e3c05c");

private:
    char m_language;
    char m_region;
    short m_variant;
};

class CNavSpeaker {
public:
    CNavSpeaker(int id, unsigned char language, unsigned char region, unsigned short variant, const CHBString &name);
    ~CNavSpeaker();

private:
    int m_0[5];
};

struct SNavSpeakerEntry {
    int m_length;
    unsigned char m_id;
    unsigned m_language;
    char m_name[1];

    const SNavSpeakerEntry *next() const __asm__("FUN_08e59d40");
};

struct SNavSpeakerList {
    int m_count;

    const SNavSpeakerEntry *first() const __asm__("FUN_08e59d2c");
};

class CNavSpeakerList {
public:
    CNavSpeakerList(int capacity);
    virtual ~CNavSpeakerList();
    int size() const __asm__("FUN_08e325fc");
    int append(const CNavSpeaker &speaker) __asm__("FUN_08e32f34");
    const CNavSpeechLanguage &language() const { return m_language; }

protected:
    int m_4[5];
    CNavSpeechLanguage m_language;
    int m_count;
    int m_36[7];
};

class CNavSpeakerListRingSp : public CNavSpeakerList {
public:
    CNavSpeakerListRingSp(const SNavSpeakerList *list);
    virtual ~CNavSpeakerListRingSp();

private:
    int readNavCoreMessage(const SNavSpeakerList *list) __asm__("FUN_081f1a10");
};

struct SSpeechLanguagePayload {
    int m_language;
    int m_region;
    int m_variant;
};

struct SSpeechSpeakerPayload {
    int m_speaker;
};

struct SSpeechTriggerPayload {
    int m_kind;
    int m_priority;
    char m_text[256];
};

struct SSpeechRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SSpeechLanguagePayload m_language;
        SSpeechSpeakerPayload m_speaker;
        SSpeechTriggerPayload m_trigger;
        int m_raw[402];
    };
};

struct SVoiceAdviceRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_audioMode;
    int m_raw[8];
};

struct SSpeechResult : public SNavCoreMessage {
    int m_result;
};

class CSNCNavSpeechOutputImpl;

class CNavSpeechRingReader {
public:
    CNavSpeechRingReader();
    virtual ~CNavSpeechRingReader();
    virtual void readRingSpeicher();
};

class CNavSpeechOutputFromMMI : public CNavSpeechRingReader {
public:
    CNavSpeechOutputFromMMI(CSNCNavSpeechOutputImpl *impl);
    virtual ~CNavSpeechOutputFromMMI();
    virtual void readRingSpeicher() __asm__("FUN_081f13b4");
    void requestLanguage(const CNavSpeechLanguage &language) __asm__("FUN_081f0f88");
    void requestAvailableSpeakers(const CHBMessageAddress &client, const CNavSpeechLanguage &language) __asm__("FUN_081f1768");
    void requestSpeaker(const unsigned char &speaker) __asm__("FUN_081f1004");
    void requestTriggerVoiceOutput(const CHBMessageAddress &client, const unsigned short &kind, const unsigned short &priority,
                                   const CHBString &text) __asm__("FUN_081f1668");

private:
    bool sendLanguageToNavCore(SSpeechRequest &message, unsigned char language, unsigned char region, unsigned variant) __asm__("FUN_081f0ee0");
    void readAvailableLanguages(const SNavCoreMessage *message) __asm__("FUN_081f10d0");
    void readLanguage(const SNavCoreMessage *message) __asm__("FUN_081f1118");
    void readAvailableSpeakers(const SNavCoreMessage *message) __asm__("FUN_081f116c");
    void readSpeaker(const SNavCoreMessage *message) __asm__("FUN_081f10a4");
    void readTriggerVoiceOutput(const SNavCoreMessage *message) __asm__("FUN_081f1294");
    void readVoiceOutput(const SNavCoreMessage *message) __asm__("FUN_081f132c");

    CSNCNavSpeechOutputImpl *m_impl;
    int m_ringSize;
    CNavSpeechLanguage m_language;
};

class CNavSpeechObject {
public:
    CNavSpeechObject();
    virtual ~CNavSpeechObject();

private:
    int m_4[4];
};

class CSNCNavSpeechOutputStub {
public:
    CSNCNavSpeechOutputStub();
    virtual ~CSNCNavSpeechOutputStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void availableSpeakersResult(const CHBMessageAddress &client, const CNavSpeechLanguage &language, const CNavSpeakerList &speakers);
    virtual void v15();
    virtual void voiceAdviceFinished(const CHBMessageAddress &client);
    virtual void voiceAdviceStarted(const CHBMessageAddress &client);
    virtual void triggerVoiceOutputResult(const CHBMessageAddress &client, const unsigned short &result);
    virtual void v19();
    virtual void v20();
    virtual void v21();
    void setError(int error) __asm__("FUN_08e4fda4");
    void setAdviceState(int state) __asm__("FUN_08e50544");

private:
    int m_4[45];
};

class CSNCNavSpeechOutputImpl : public CNavSpeechObject, public CSNCNavSpeechOutputStub, public CNavSpeechRingReader {
    friend class CNavSpeechOutputFromMMI;

public:
    CSNCNavSpeechOutputImpl();
    virtual ~CSNCNavSpeechOutputImpl();
    virtual void requestLanguage(const CNavSpeechLanguage &language) __asm__("FUN_081f06a4");
    virtual void requestAvailableSpeakers(const CHBMessageAddress &client, const CNavSpeechLanguage &language) __asm__("FUN_081f06cc");
    virtual void requestSpeaker(const unsigned char &speaker) __asm__("FUN_081f0708");
    virtual void requestVoiceAdvice(const CHBMessageAddress &client, const unsigned char &audioMode) __asm__("FUN_081f07a0");
    virtual void cancelVoiceAdvice() __asm__("FUN_081f08ac");
    virtual void requestTriggerVoiceOutput(const CHBMessageAddress &client, const unsigned short &kind, const unsigned short &priority,
                                           const CHBString &text) __asm__("FUN_081f094c");
    virtual void readRingSpeicher() __asm__("FUN_081f0978");
    virtual void readRing() __asm__("FUN_081f09fc");

private:
    int sendOrder(int auftragstyp, int audioMode) __asm__("FUN_081f0724");
    void setNotification(int isRestarted) __asm__("FUN_081f0aec");
    void readVoiceAdviceResult(const SNavCoreMessage *message) __asm__("FUN_081f098c");
    void readVoiceAdviceProcessing(const SNavCoreMessage *message) __asm__("FUN_081f09b6");
    void readVoiceRequestResult(const SNavCoreMessage *message) __asm__("FUN_081f09e0");

    CNavOrderVector m_auftragVector;
    int m_ringSize;
    int m_audioMode;
    CHBMessageAddress m_client;
    CNavSpeechOutputFromMMI m_fromMMI;
};

extern CNavCoreRingSpeicher speechRingSpeicher __asm__("d_09a7691c");
extern CNavCoreRingSpeicher speechRingSpeicherMMI __asm__("d_09a7692c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void copyNavText(char *target, const CHBString &source, int size) __asm__("FUN_08e46550");

#endif
