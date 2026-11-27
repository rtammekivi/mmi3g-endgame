#pragma interface

#include "CHBClientBase.h"

class CHBClient_08540374;

class CNdrServiceClientBaseBroker {
public:
    static CNdrServiceClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0853fc78");
    void detach(CHBClient_08540374 *client) __asm__("FUN_0853fd20");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0853fcd8");
};

class CHBClient_08540374 {
public:
    CHBClient_08540374();
    virtual ~CHBClient_08540374();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CNdrServiceClientBase : public CHBClient_08540374, public CHBListener_093d4d2c {
public:
    CNdrServiceClientBase(void *context);
    virtual ~CNdrServiceClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0853fb70");
    virtual int vf3() __asm__("FUN_0853fad4");
    virtual int vf4() __asm__("FUN_0853fae8");
    virtual int vf5() __asm__("FUN_0853fafc");
    virtual int vf6() __asm__("FUN_0853fb10");
    virtual int vf7() __asm__("FUN_0853fb24");
    virtual void notify1() __asm__("FUN_0853fb44");
    virtual void notify2() __asm__("FUN_0853fb60");

private:
    CNdrServiceClientBaseBroker *m_broker;
    int m_24;
};
