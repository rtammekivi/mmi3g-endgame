#ifndef CWAVEPLAYERPRESCTRL_H
#define CWAVEPLAYERPRESCTRL_H

#pragma interface

#include "CSGSpeechIO.h"
#include "CHBString.h"

struct CWavePlayerEvent {
    int reason() const { return m_reason; }

    char m_0[20];
    int m_reason;
    unsigned short m_18;
    unsigned short m_functionId;
};

class CWavePlayerSetUpProperty {
public:
    int setWave(int wave) __asm__("FUN_089b76dc");
    int setChannel(unsigned char channel) __asm__("FUN_089b7690");
    int setPriority(int priority) __asm__("FUN_089b7774");
    int setMode(int mode) __asm__("FUN_089b7728");
    int send() __asm__("FUN_08c6d43a");
};

class CWavePlayerPlayProperty {
public:
    int setCommand(int command) __asm__("FUN_089b77c0");
    int send() __asm__("FUN_08c6d43a");
};

class CWavePlayerLogDevice : public CMostLogDevice {
public:
    CWavePlayerSetUpProperty *setUp() __asm__("FUN_0904fc84");
    CWavePlayerPlayProperty *play() __asm__("FUN_0904fc98");
};

class CWavePlayerStub {
public:
    CWavePlayerStub();
    virtual ~CWavePlayerStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void responseStatus(const int &status);
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    void setSampleRate(short rate) __asm__("FUN_091c6494");
    void setStatus(const int &status) __asm__("FUN_091c6470");
    short sampleRate() const { return m_sampleRate; }

private:
    char m_4[104];
    short m_sampleRate;
    char m_6e[14];
};

class CWavePlayerListener {
public:
    CWavePlayerListener();
    virtual ~CWavePlayerListener();
};

extern "C" void *memcpy(void *to, const void *from, unsigned size);

class CWavePlayerMapping {
public:
    CWavePlayerMapping(const CWavePlayerMapping &other) { memcpy(this, &other, sizeof(*this)); }
    int instance() const __asm__("FUN_089b7628");
    int count() const __asm__("FUN_089b763a");
    int at(int index) const __asm__("FUN_089b764a");
    int sampleRate() const __asm__("FUN_089b767e");

private:
    int m_0[5];
};

class CWavePlayerService {
public:
    CWavePlayerService(const CHBString &name, CWavePlayerListener *listener);
    ~CWavePlayerService();

private:
    int m_0[14];
};

class CWavePlayerRegistration {
public:
    CWavePlayerRegistration(const CHBString &name, CWavePlayerService *service);
    ~CWavePlayerRegistration();

private:
    int m_0[29];
};

class CWavePlayerPresCtrl : public CHBObject,
                            public CWavePlayerStub,
                            public CMostEventListener,
                            public CAudioManagementClient,
                            public CWavePlayerListener {
public:
    CWavePlayerPresCtrl(const CWavePlayerMapping &mapping);
    virtual ~CWavePlayerPresCtrl();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    void processEvent(const CWavePlayerEvent &event) __asm__("FUN_089b7f80");
    void processAudioManagement() __asm__("FUN_089b87ec");
    void playWave(int channel, unsigned wave) __asm__("FUN_089b8040");

private:
    void processSetUp() __asm__("FUN_089b7ef8");
    void processPlay() __asm__("FUN_089b7d90");
    void setState(int state) __asm__("FUN_089b7d10");

    CHBString m_name;
    int m_instance;
    CSGAudioManagementProxy *m_audioManagement;
    CWavePlayerLogDevice *m_device;
    int m_state;
    short m_channel;
    unsigned short m_wave;
    CWavePlayerMapping m_mapping;
    CWavePlayerService m_service;
    CWavePlayerRegistration m_registration;
    int m_registered;
    int m_started;
};

#endif
