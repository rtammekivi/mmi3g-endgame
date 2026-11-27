#pragma interface

#include "CHBClientBase.h"

class CHBClient_08fdd90c;

class CSGTelephonyDeviceDialUpClientBaseBroker {
public:
    static CSGTelephonyDeviceDialUpClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08fdd188");
    void detach(CHBClient_08fdd90c *client) __asm__("FUN_08fdd200");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08fdd1b8");
};

class CHBClient_08fdd90c {
public:
    CHBClient_08fdd90c();
    virtual ~CHBClient_08fdd90c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGTelephonyDeviceDialUpClientBase : public CHBClient_08fdd90c, public CHBListener_093d4d2c {
public:
    CSGTelephonyDeviceDialUpClientBase(void *context);
    virtual ~CSGTelephonyDeviceDialUpClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08fdd008");
    virtual int vf3() __asm__("FUN_08fdcef4");
    virtual int vf4() __asm__("FUN_08fdcf08");
    virtual int vf5() __asm__("FUN_08fdcf1c");
    virtual int vf6() __asm__("FUN_08fdcf30");
    virtual int vf7() __asm__("FUN_08fdcf44");
    virtual int vf8() __asm__("FUN_08fdcf58");
    virtual int vf9() __asm__("FUN_08fdcf6c");
    virtual int vf10() __asm__("FUN_08fdcf80");
    virtual int vf11() __asm__("FUN_08fdcf94");
    virtual int vf12() __asm__("FUN_08fdcfa8");
    virtual int vf13() __asm__("FUN_08fdcfbc");
    virtual void notify1() __asm__("FUN_08fdcfdc");
    virtual void notify2() __asm__("FUN_08fdcff8");

private:
    CSGTelephonyDeviceDialUpClientBaseBroker *m_broker;
    int m_24;
};
