#ifndef CSGSPEECHIO_H
#define CSGSPEECHIO_H

#pragma interface

#include "CSGMicrophone.h"

extern const CHBTraceInfo speechIOTrace __asm__("d_09d08c70");

class CHBMessage;

class CAudioManagementClient {
public:
    CAudioManagementClient();
    virtual ~CAudioManagementClient();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4[3];
};

class CSGAudioManagementProxy {
public:
    static CSGAudioManagementProxy *attach(const char *name) __asm__("FUN_0839075c");
    void request(unsigned id, CAudioManagementClient *client) __asm__("FUN_0839085c");
};

class CSGSpeechIOStub {
public:
    CSGSpeechIOStub();
    virtual ~CSGSpeechIOStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();

private:
    char m_4[104];
};

class CSGSpeechIO : public CHBObject,
                    public CSGSpeechIOStub,
                    public CAudioManagementClient,
                    public CMostEventListener {
public:
    CSGSpeechIO();
    virtual ~CSGSpeechIO();
    virtual void onMessage(CHBMessage *msg);
    virtual void onEvent(void *event);

private:
    CSGAudioManagementProxy *m_audioManagement;
    CMostLogDevice *m_device;
};

#endif
