#ifndef CNAVEXDEVICESPEECHOUTPUT_H
#define CNAVEXDEVICESPEECHOUTPUT_H

#pragma interface

#include "CNavExDeviceFunctions.h"

class CNavExDeviceSpeechOutputClient {
public:
    CNavExDeviceSpeechOutputClient();
    virtual ~CNavExDeviceSpeechOutputClient();

private:
    int m_4[40];
};

class CNavExDeviceSpeechOutput {
public:
    CNavExDeviceSpeechOutput(int instance);
    virtual ~CNavExDeviceSpeechOutput();
    void responseSpeech_Language(const CNavLanguage &language, int state) __asm__("FUN_08e225f0");
    void responseSpeech_AvailableSpeakers(const CMostHandle &handle, const CNavLanguage &language, const CNavWritable &speakers) __asm__("FUN_08e226d8");

private:
    void registerClients() __asm__("FUN_08e227e8");

    CNavExDeviceSpeechOutputClient m_client;
    unsigned char m_instance;
    CNavExRemoteDevice *m_device;
    CNavDataBuffer m_buffer;
};

#endif
