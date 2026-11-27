#pragma interface

#include "CHBClientBase.h"

class CHBClient_091b780c;

class CSPHTelephonyStatesClientBaseBroker {
public:
    static CSPHTelephonyStatesClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091b725c");
    void detach(CHBClient_091b780c *client) __asm__("FUN_091b732c");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091b72bc");
    void request(int id, CHBClient_091b780c *client) __asm__("FUN_091b7304");
    void cancel(int id, CHBClient_091b780c *client) __asm__("FUN_091b7318");
};

class CHBClient_091b780c {
public:
    CHBClient_091b780c();
    virtual ~CHBClient_091b780c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHTelephonyStatesClientBase : public CHBClient_091b780c, public CHBListener_093d4d2c {
public:
    CSPHTelephonyStatesClientBase(void *context);
    virtual ~CSPHTelephonyStatesClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091b6c48");
    virtual int vf3() __asm__("FUN_091b6bd4");
    virtual int vf4() __asm__("FUN_091b6be8");
    virtual int vf5() __asm__("FUN_091b6bfc");
    virtual void notify1() __asm__("FUN_091b6c1c");
    virtual void notify2() __asm__("FUN_091b6c38");

    void request(int id, bool start) __asm__("FUN_091b6b8c");

private:
    CSPHTelephonyStatesClientBaseBroker *m_broker;
    int m_24;
};
