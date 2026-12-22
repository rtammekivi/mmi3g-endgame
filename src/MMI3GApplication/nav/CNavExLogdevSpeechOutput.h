#ifndef CNAVEXLOGDEVSPEECHOUTPUT_H
#define CNAVEXLOGDEVSPEECHOUTPUT_H

#pragma interface

#include "CNavExLogdevFunctions.h"

class CNavExLogdevSpeechOutputClient {
public:
    CNavExLogdevSpeechOutputClient();
    virtual ~CNavExLogdevSpeechOutputClient();
    void setSession(int session) { m_session = session; }
    void clearSession() { m_session = 0; }

private:
    int m_4[32];
    unsigned short m_session;
};

class CNavExLogdevSpeechOutput {
public:
    CNavExLogdevSpeechOutput(int instance);
    virtual ~CNavExLogdevSpeechOutput();
    void setSpeech_Language(const CNavLanguage &language) __asm__("FUN_08e2aa50");
    void requestSpeech_AvailableSpeakers(unsigned char language, unsigned char region, unsigned short variant) __asm__("FUN_08e2ab90");
    int responseSpeech_Language(CNavLanguage &language, unsigned char &state) __asm__("FUN_08e2acd0");
    int responseSpeech_AvailableSpeakers(CNavLanguage &language, CNavSpeakers &speakers) __asm__("FUN_08e2ad78");

private:
    CNavExLogdevSpeechOutputClient m_client;
    unsigned char m_instance;
    CNavExLogicalDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
