#ifndef CNAVDEVICESPEECHOUTPUTCTRL_H
#define CNAVDEVICESPEECHOUTPUTCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"
#include "CNavSpeechTypes.h"

class CSNCNavSpeechOutputClient {
public:
    CSNCNavSpeechOutputClient();
    virtual ~CSNCNavSpeechOutputClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CSNCNavSpeechOutputProxy {
public:
    void registerUpdate(unsigned id, CSNCNavSpeechOutputClient *client) __asm__("FUN_081ce568");
    void unregister(CSNCNavSpeechOutputClient *client) __asm__("FUN_081ce57c");
    void release() __asm__("FUN_081ce520");
};

CSNCNavSpeechOutputProxy *getCSNCNavSpeechOutputProxy(const char *name) __asm__("FUN_081ce4f4");

class CNavExDeviceSpeechOutput {
public:
    CNavExDeviceSpeechOutput(int instance);
    ~CNavExDeviceSpeechOutput();
    void responseSpeech_AvailableLanguages(const CNavSpeechLanguages &languages) __asm__("FUN_08e22558");
    void responseSpeech_Language(const CNavSpeechLanguage &language, int speaker) __asm__("FUN_08e225f0");
    void responseSpeech_AvailableSpeakers(const CMostHandle &handle, const CNavSpeechLanguage &language, const CNavSpeakers &speakers) __asm__("FUN_08e226d8");

private:
    int m_0;
};

class CNavDeviceSpeechOutputCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavSpeechOutputClient {
public:
    CNavDeviceSpeechOutputCtrl(int instance);
    virtual ~CNavDeviceSpeechOutputCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavSpeechOutputProxy *m_proxy;
    CNavExDeviceSpeechOutput m_device;
};

#endif
