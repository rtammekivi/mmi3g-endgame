#pragma interface

#include "CHBClientBase.h"

class CHBClient_09129b30;

class CSPHAMEngineeringClientBaseBroker {
public:
    static CSPHAMEngineeringClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_09129388");
    void detach(CHBClient_09129b30 *client) __asm__("FUN_09129440");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091293d0");
    void request(int id, CHBClient_09129b30 *client) __asm__("FUN_09129418");
    void cancel(int id, CHBClient_09129b30 *client) __asm__("FUN_0912942c");
};

class CHBClient_09129b30 {
public:
    CHBClient_09129b30();
    virtual ~CHBClient_09129b30();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPHAMEngineeringClientBase : public CHBClient_09129b30, public CHBListener_093d4d2c {
public:
    CSPHAMEngineeringClientBase(void *context);
    virtual ~CSPHAMEngineeringClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091286d8");
    virtual int vf3() __asm__("FUN_09128574");
    virtual int vf4() __asm__("FUN_09128588");
    virtual int vf5() __asm__("FUN_0912859c");
    virtual int vf6() __asm__("FUN_091285b0");
    virtual int vf7() __asm__("FUN_091285c4");
    virtual int vf8() __asm__("FUN_091285d8");
    virtual int vf9() __asm__("FUN_091285ec");
    virtual int vf10() __asm__("FUN_09128600");
    virtual int vf11() __asm__("FUN_09128614");
    virtual int vf12() __asm__("FUN_09128628");
    virtual int vf13() __asm__("FUN_0912863c");
    virtual int vf14() __asm__("FUN_09128650");
    virtual int vf15() __asm__("FUN_09128664");
    virtual int vf16() __asm__("FUN_09128678");
    virtual int vf17() __asm__("FUN_0912868c");
    virtual void notify1() __asm__("FUN_091286ac");
    virtual void notify2() __asm__("FUN_091286c8");

    void request(int id, bool start) __asm__("FUN_0912852c");

private:
    CSPHAMEngineeringClientBaseBroker *m_broker;
    int m_24;
};
