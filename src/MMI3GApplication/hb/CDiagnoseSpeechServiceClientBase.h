#pragma interface

#include "CHBClientBase.h"

class CHBClient_09087fac;

class CDiagnoseSpeechServiceClientBaseBroker {
public:
    static CDiagnoseSpeechServiceClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_090878ac");
    void detach(CHBClient_09087fac *client) __asm__("FUN_0908794c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_090878dc");
    void request(int id, CHBClient_09087fac *client) __asm__("FUN_09087924");
    void cancel(int id, CHBClient_09087fac *client) __asm__("FUN_09087938");
};

class CHBClient_09087fac {
public:
    CHBClient_09087fac();
    virtual ~CHBClient_09087fac();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CDiagnoseSpeechServiceClientBase : public CHBClient_09087fac, public CHBListener_093d4d2c {
public:
    CDiagnoseSpeechServiceClientBase(void *context);
    virtual ~CDiagnoseSpeechServiceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_09086b1c");
    virtual int vf3() __asm__("FUN_09086990");
    virtual int vf4() __asm__("FUN_090869a4");
    virtual int vf5() __asm__("FUN_090869b8");
    virtual int vf6() __asm__("FUN_090869cc");
    virtual int vf7() __asm__("FUN_090869e0");
    virtual int vf8() __asm__("FUN_090869f4");
    virtual int vf9() __asm__("FUN_09086a08");
    virtual int vf10() __asm__("FUN_09086a1c");
    virtual int vf11() __asm__("FUN_09086a30");
    virtual int vf12() __asm__("FUN_09086a44");
    virtual int vf13() __asm__("FUN_09086a58");
    virtual int vf14() __asm__("FUN_09086a6c");
    virtual int vf15() __asm__("FUN_09086a80");
    virtual int vf16() __asm__("FUN_09086a94");
    virtual int vf17() __asm__("FUN_09086aa8");
    virtual int vf18() __asm__("FUN_09086abc");
    virtual int vf19() __asm__("FUN_09086ad0");
    virtual void notify1() __asm__("FUN_09086af0");
    virtual void notify2() __asm__("FUN_09086b0c");

    void request(int id, bool start) __asm__("FUN_09086948");

private:
    CDiagnoseSpeechServiceClientBaseBroker *m_broker;
    int m_24;
};
