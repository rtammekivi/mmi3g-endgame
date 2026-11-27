#pragma interface

#include "CHBClientBase.h"

class CHBClient_08608d14;

class CSPSwdlConfigClientBaseBroker {
public:
    static CSPSwdlConfigClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_086082c8");
    void detach(CHBClient_08608d14 *client) __asm__("FUN_08608368");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_086082f8");
    void request(int id, CHBClient_08608d14 *client) __asm__("FUN_08608340");
    void cancel(int id, CHBClient_08608d14 *client) __asm__("FUN_08608354");
};

class CHBClient_08608d14 {
public:
    CHBClient_08608d14();
    virtual ~CHBClient_08608d14();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPSwdlConfigClientBase : public CHBClient_08608d14, public CHBListener_093d4d2c {
public:
    CSPSwdlConfigClientBase(void *context);
    virtual ~CSPSwdlConfigClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0860810c");
    virtual int vf3() __asm__("FUN_0860800c");
    virtual int vf4() __asm__("FUN_08608020");
    virtual int vf5() __asm__("FUN_08608034");
    virtual int vf6() __asm__("FUN_08608048");
    virtual int vf7() __asm__("FUN_0860805c");
    virtual int vf8() __asm__("FUN_08608070");
    virtual int vf9() __asm__("FUN_08608084");
    virtual int vf10() __asm__("FUN_08608098");
    virtual int vf11() __asm__("FUN_086080ac");
    virtual int vf12() __asm__("FUN_086080c0");
    virtual void notify1() __asm__("FUN_086080e0");
    virtual void notify2() __asm__("FUN_086080fc");

    void request(int id, bool start) __asm__("FUN_08607fc4");

private:
    CSPSwdlConfigClientBaseBroker *m_broker;
    int m_24;
};
