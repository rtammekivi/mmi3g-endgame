#pragma interface

#include "CHBClientBase.h"

class CHBClient_080d217c;

class CGMapWindowManagerClientBaseBroker {
public:
    static CGMapWindowManagerClientBaseBroker *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_080d1960");
    void detach(CHBClient_080d217c *client) __asm__("FUN_080d19d8");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_080d1990");
};

class CHBClient_080d217c {
public:
    CHBClient_080d217c();
    virtual ~CHBClient_080d217c();
    virtual void onMessage(CHBMessage *msg) = 0;

private:
    int m_4;
    int m_8;
    int m_12;
};

class CGMapWindowManagerClientBase : public CHBClient_080d217c, public CHBListener_093d4d2c {
public:
    CGMapWindowManagerClientBase(void *context);
    virtual ~CGMapWindowManagerClientBase();
    virtual void onMessage(CHBMessage *msg) __asm__("FUN_080d176c");
    virtual int vf3() __asm__("FUN_080d161c");
    virtual int vf4() __asm__("FUN_080d1630");
    virtual int vf5() __asm__("FUN_080d1644");
    virtual int vf6() __asm__("FUN_080d1658");
    virtual int vf7() __asm__("FUN_080d166c");
    virtual int vf8() __asm__("FUN_080d1680");
    virtual int vf9() __asm__("FUN_080d1694");
    virtual int vf10() __asm__("FUN_080d16a8");
    virtual int vf11() __asm__("FUN_080d16bc");
    virtual int vf12() __asm__("FUN_080d16d0");
    virtual int vf13() __asm__("FUN_080d16e4");
    virtual int vf14() __asm__("FUN_080d16f8");
    virtual int vf15() __asm__("FUN_080d170c");
    virtual int vf16() __asm__("FUN_080d1720");
    virtual void notify1() __asm__("FUN_080d1740");
    virtual void notify2() __asm__("FUN_080d175c");

private:
    CGMapWindowManagerClientBaseBroker *m_broker;
    int m_24;
};
