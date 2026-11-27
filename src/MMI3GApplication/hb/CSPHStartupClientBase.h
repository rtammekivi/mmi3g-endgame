#pragma interface

#include "CHBClientBase.h"

class CHBClient_0871e548;

class CSPHStartupClientBaseBroker {
public:
    static CSPHStartupClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_0871dde8");
    void detach(CHBClient_0871e548 *client) __asm__("FUN_0871dea0");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_0871de30");
    void request(int id, CHBClient_0871e548 *client) __asm__("FUN_0871de78");
    void cancel(int id, CHBClient_0871e548 *client) __asm__("FUN_0871de8c");
};

class CHBClient_0871e548 {
public:
    CHBClient_0871e548();
    virtual ~CHBClient_0871e548();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHStartupClientBase : public CHBClient_0871e548, public CHBListener_093d4d2c {
public:
    CSPHStartupClientBase(void *context);
    virtual ~CSPHStartupClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_0871db6c");
    virtual int vf3() __asm__("FUN_0871d9f4");
    virtual int vf4() __asm__("FUN_0871da08");
    virtual int vf5() __asm__("FUN_0871da1c");
    virtual int vf6() __asm__("FUN_0871da30");
    virtual int vf7() __asm__("FUN_0871da44");
    virtual int vf8() __asm__("FUN_0871da58");
    virtual int vf9() __asm__("FUN_0871da6c");
    virtual int vf10() __asm__("FUN_0871da80");
    virtual int vf11() __asm__("FUN_0871da94");
    virtual int vf12() __asm__("FUN_0871daa8");
    virtual int vf13() __asm__("FUN_0871dabc");
    virtual int vf14() __asm__("FUN_0871dad0");
    virtual int vf15() __asm__("FUN_0871dae4");
    virtual int vf16() __asm__("FUN_0871daf8");
    virtual int vf17() __asm__("FUN_0871db0c");
    virtual int vf18() __asm__("FUN_0871db20");
    virtual void notify1() __asm__("FUN_0871db40");
    virtual void notify2() __asm__("FUN_0871db5c");

    void request(int id, bool start) __asm__("FUN_0871d9ac");

private:
    CSPHStartupClientBaseBroker *m_broker;
    int m_24;
};
