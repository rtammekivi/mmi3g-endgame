#pragma interface

#include "CHBClientBase.h"

class CHBClient_0852b2ec;

class CSGDTCPParamsProviderClientBaseBroker {
public:
    static CSGDTCPParamsProviderClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0852abec");
    void detach(CHBClient_0852b2ec *client) __asm__("FUN_0852ac64");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0852ac1c");
};

class CHBClient_0852b2ec {
public:
    CHBClient_0852b2ec();
    virtual ~CHBClient_0852b2ec();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSGDTCPParamsProviderClientBase : public CHBClient_0852b2ec, public CHBListener_093d4d2c {
public:
    CSGDTCPParamsProviderClientBase(void *context);
    virtual ~CSGDTCPParamsProviderClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0852aad4");
    virtual int vf3() __asm__("FUN_0852aa24");
    virtual int vf4() __asm__("FUN_0852aa38");
    virtual int vf5() __asm__("FUN_0852aa4c");
    virtual int vf6() __asm__("FUN_0852aa60");
    virtual int vf7() __asm__("FUN_0852aa74");
    virtual int vf8() __asm__("FUN_0852aa88");
    virtual void notify1() __asm__("FUN_0852aaa8");
    virtual void notify2() __asm__("FUN_0852aac4");

private:
    CSGDTCPParamsProviderClientBaseBroker *m_broker;
    int m_24;
};
