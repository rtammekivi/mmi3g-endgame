#pragma interface

#include "CHBClientBase.h"

class CHBClient_091cde04;

class CSPProfileManagerClientBaseBroker {
public:
    static CSPProfileManagerClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_091cd5c0");
    void detach(CHBClient_091cde04 *client) __asm__("FUN_091cd638");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_091cd5f0");
};

class CHBClient_091cde04 {
public:
    CHBClient_091cde04();
    virtual ~CHBClient_091cde04();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CSPProfileManagerClientBase : public CHBClient_091cde04, public CHBListener_093d4d2c {
public:
    CSPProfileManagerClientBase(void *context);
    virtual ~CSPProfileManagerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_091cca0c");
    virtual int vf3() __asm__("FUN_091cc8e4");
    virtual int vf4() __asm__("FUN_091cc8f8");
    virtual int vf5() __asm__("FUN_091cc90c");
    virtual int vf6() __asm__("FUN_091cc920");
    virtual int vf7() __asm__("FUN_091cc934");
    virtual int vf8() __asm__("FUN_091cc948");
    virtual int vf9() __asm__("FUN_091cc95c");
    virtual int vf10() __asm__("FUN_091cc970");
    virtual int vf11() __asm__("FUN_091cc984");
    virtual int vf12() __asm__("FUN_091cc998");
    virtual int vf13() __asm__("FUN_091cc9ac");
    virtual int vf14() __asm__("FUN_091cc9c0");
    virtual void notify1() __asm__("FUN_091cc9e0");
    virtual void notify2() __asm__("FUN_091cc9fc");

private:
    CSPProfileManagerClientBaseBroker *m_broker;
    int m_24;
};
