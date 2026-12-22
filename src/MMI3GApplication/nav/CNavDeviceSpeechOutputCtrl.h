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

struct CSNCNavSpeechOutputMessage;

class CSNCNavSpeechOutputProxy : public CHBRequestProxy {
public:
    CSNCNavSpeechOutputMessage *createMessage(int id) __asm__("FUN_081ce594");
    void registerUpdate(unsigned id, CSNCNavSpeechOutputClient *client) __asm__("FUN_081ce568");
    void setLanguage(const CMostHandle &handle, const CNavSpeechLanguage &language) __asm__("FUN_081ce628");
    void testSpeech(const CMostHandle &handle, unsigned short speaker, unsigned short volume, const CHBString &text) __asm__("FUN_081ce734");
    void unregister(CSNCNavSpeechOutputClient *client) __asm__("FUN_081ce57c");
    void release() __asm__("FUN_081ce520");

    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    char m_20[192];
    CNavSpeechLanguage m_language;
    unsigned char m_speaker;
    CMostHandle m_handle;
    CNavSpeakers m_speakers;
    unsigned char m_active;
    unsigned short m_testResult;
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
};

CSNCNavSpeechOutputProxy *getCSNCNavSpeechOutputProxy(const char *name) __asm__("FUN_081ce4f4");

class CNavExDeviceSpeechOutput {
public:
    CNavExDeviceSpeechOutput(int instance);
    ~CNavExDeviceSpeechOutput();
    int requestLanguage(CNavSpeechLanguage &language) __asm__("FUN_08e22460");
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
    void onNotification(const CMostEvent &event) __asm__("FUN_081bbef8");
    void onCommand(const CMostEvent &event) __asm__("FUN_081bc220");
    void onConnected() __asm__("FUN_081bc00c");
    void onDisconnected() __asm__("FUN_081bc054");
    void getAvailableSpeakers(const CMostHandle &handle) __asm__("FUN_081bc0d4");
    void setLanguage() __asm__("FUN_081bc080");
    void setSpeaker() __asm__("FUN_081bc130");
    void startOutput(const CMostHandle &handle) __asm__("FUN_081bc164");
    void abortOutput() __asm__("FUN_081bc1a0");
    void startTest(const CMostHandle &handle) __asm__("FUN_081bc1b8");
    void updateLanguages(const SNCUpdate &update) __asm__("FUN_081bbdb4");
    void updateVolume(const SNCUpdate &update) __asm__("FUN_081bbdd8");
    void updateOutput(const SNCUpdate &update) __asm__("FUN_081bc41c");
    void handleLanguage(const SNCUpdate &update) __asm__("FUN_081bbe18");
    void handleAvailableSpeakers(const SNCUpdate &update) __asm__("FUN_081bbe48");
    void handleStatus(const SNCUpdate &update) __asm__("FUN_081bbe9c");
    void handleOutputStarted(const SNCUpdate &update) __asm__("FUN_081bc4a0");
    void handleOutputFinished(const SNCUpdate &update) __asm__("FUN_081bc4fc");
    void handleTestResult(const SNCUpdate &update) __asm__("FUN_081bc558");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081bc5d4");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavSpeechOutputProxy *m_proxy;
    CNavExDeviceSpeechOutput m_device;
};

#endif
