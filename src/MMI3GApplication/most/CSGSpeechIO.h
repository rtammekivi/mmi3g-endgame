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

unsigned speechIOSourceCount() __asm__("FUN_0897a682");
int speechIOSource(int index) __asm__("FUN_0897a694");
int speechIOSourceNumber(int source) __asm__("FUN_0897a6fc");
unsigned speechIOSinkCount() __asm__("FUN_0897a634");
int speechIOSink(int index) __asm__("FUN_0897a644");
int speechIOSinkNumber(int sink) __asm__("FUN_0897a664");

class CSGAudioManagementProxy {
public:
    static CSGAudioManagementProxy *attach(const char *name) __asm__("FUN_0839075c");
    static void detach(const char *name) __asm__("FUN_083907e4");
    void request(unsigned id, CAudioManagementClient *client) __asm__("FUN_0839085c");
    void registerSource(const int &source, unsigned char block, unsigned char instance, int number) __asm__("FUN_08390948");
    void registerSink(const int &sink, unsigned char block, unsigned char instance, int number) __asm__("FUN_083909fc");
    const int &state() const { return m_state; }
    const int &registered() const { return m_registered; }
    int isReady() const
    {
        int state = this->state();
        int registered = this->registered();
        int active = state == 2;
        int known = registered == 1;
        return active & known;
    }

private:
    char m_0[100];
    int m_registered;
    char m_68[132];
    int m_state;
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
    void registerDevices() __asm__("FUN_089c7694");

    CSGAudioManagementProxy *m_audioManagement;
    CMostLogDevice *m_device;
};

#endif
