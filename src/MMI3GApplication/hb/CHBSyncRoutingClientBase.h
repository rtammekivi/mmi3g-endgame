#pragma interface

#include "CHBClientBase.h"

class CHBClient_08de84b8;

class CHBSyncRoutingClientBaseBroker {
public:
    static CHBSyncRoutingClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_08de7b74");
    void detach(CHBClient_08de84b8 *client) __asm__("FUN_08de7c44");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_08de7bd4");
    void request(int id, CHBClient_08de84b8 *client) __asm__("FUN_08de7c1c");
    void cancel(int id, CHBClient_08de84b8 *client) __asm__("FUN_08de7c30");
};

class CHBClient_08de84b8 {
public:
    CHBClient_08de84b8();
    virtual ~CHBClient_08de84b8();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CHBSyncRoutingClientBase : public CHBClient_08de84b8, public CHBListener_093d4d2c {
public:
    CHBSyncRoutingClientBase(void *context);
    virtual ~CHBSyncRoutingClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_08de6ee8");
    virtual int vf3() __asm__("FUN_08de6dd4");
    virtual int vf4() __asm__("FUN_08de6de8");
    virtual int vf5() __asm__("FUN_08de6dfc");
    virtual int vf6() __asm__("FUN_08de6e10");
    virtual int vf7() __asm__("FUN_08de6e24");
    virtual int vf8() __asm__("FUN_08de6e38");
    virtual int vf9() __asm__("FUN_08de6e4c");
    virtual int vf10() __asm__("FUN_08de6e60");
    virtual int vf11() __asm__("FUN_08de6e74");
    virtual int vf12() __asm__("FUN_08de6e88");
    virtual int vf13() __asm__("FUN_08de6e9c");
    virtual void notify1() __asm__("FUN_08de6ebc");
    virtual void notify2() __asm__("FUN_08de6ed8");

    void request(int id, bool start) __asm__("FUN_08de6d8c");

private:
    CHBSyncRoutingClientBaseBroker *m_broker;
    int m_24;
};
