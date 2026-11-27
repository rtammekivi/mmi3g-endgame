#pragma interface

#include "CHBClientBase.h"

class CHBClient_091d1d5c;

class CSPProfMgrBTHSClientBaseBroker {
public:
    static CSPProfMgrBTHSClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091d1740");
    void detach(CHBClient_091d1d5c *client) __asm__("FUN_091d17b8");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091d1770");
};

class CHBClient_091d1d5c {
public:
    CHBClient_091d1d5c();
    virtual ~CHBClient_091d1d5c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPProfMgrBTHSClientBase : public CHBClient_091d1d5c, public CHBListener_093d4d2c {
public:
    CSPProfMgrBTHSClientBase(void *context);
    virtual ~CSPProfMgrBTHSClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091d102c");
    virtual int vf3() __asm__("FUN_091d0fb8");
    virtual int vf4() __asm__("FUN_091d0fcc");
    virtual int vf5() __asm__("FUN_091d0fe0");
    virtual void notify1() __asm__("FUN_091d1000");
    virtual void notify2() __asm__("FUN_091d101c");

private:
    CSPProfMgrBTHSClientBaseBroker *m_broker;
    int m_24;
};
